#!/bin/sh
# Builds and runs the parser fuzz target with libFuzzer and ASan/UBSan.
# Usage: FUZZ_SECONDS=60 sh tests/run_fuzz.sh [extra libFuzzer args]
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
seconds=${FUZZ_SECONDS:-60}
max_len=${FUZZ_MAX_LEN:-8192}
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/src/sources" "$tmp/curl" "$tmp/corpus"
cp "$here"/src/json.h "$here"/src/lyrics_finder.h "$here"/src/lyrics_finder.cpp "$tmp/src/"
cp "$here"/src/sources/match.h "$here"/src/sources/paxsenix.* "$here"/src/sources/musixmatch.* "$tmp/src/sources/"
cp "$here"/tests/fuzz_parsers.cpp "$tmp/fuzz.cpp"
cat > "$tmp/curl/curl.h" <<'H'
#pragma once
struct curl_slist { char *data; curl_slist *next; };
inline curl_slist *curl_slist_append(curl_slist *l, const char *) { return l ? l : new curl_slist{nullptr, nullptr}; }
inline void curl_global_init(long) {}
#define CURL_GLOBAL_DEFAULT 0
H
cat > "$tmp/src/utils.h" <<'H'
#pragma once
#include <string>
#include <vector>
#include "../curl/curl.h"
struct parsed_lyrics { std::string lyrics; bool sync; };
std::string text_downloader(curl_slist *slist, const std::string &url, const std::string &post);
std::string urlencode(const std::string &s);
H
printf '%s' '{"message":{"body":{"richsync":{"richsync_body":"{\"ts\":0,\"l\":[{\"c\":\"hi\",\"o\":0}]}"}}}}' > "$tmp/corpus/richsync"
printf '%s' '{"data":[{"attributes":{"playParams":{"id":"1"}},"durationInMillis":1000}]}' > "$tmp/corpus/apple"
printf '%s' '{"s":"\ud834\udd1e\ud800"}' > "$tmp/corpus/json"
printf '%s' 'junk {"a":[1,2,{"b":"c"}]}' > "$tmp/corpus/jsonp"
cd "$tmp"
${CXX:-clang++} -std=c++20 -O1 -g -Wall -Wextra \
    -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
    -DLYRICFINDER_NO_LEGACY -I. fuzz.cpp \
    src/sources/paxsenix.cpp src/sources/musixmatch.cpp src/lyrics_finder.cpp \
    -pthread -o fuzz
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
    ./fuzz -max_total_time="$seconds" -max_len="$max_len" -rss_limit_mb=2048 corpus "$@"
