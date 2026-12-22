// Fuzz target for untrusted provider input: JSON parser, Paxsenix and
// Musixmatch response conversion, and lyric text helpers.
#include "src/json.h"
#include "src/lyrics_finder.h"
#include "src/sources/paxsenix.h"
#include "src/sources/musixmatch.h"
#include <cstddef>
#include <cstdint>
#include <string>

// Stubs so the pure parsers link without libcurl or the GTK front end.
struct curl_slist;
std::string text_downloader(curl_slist *, const std::string &, const std::string &) { return {}; }
std::string urlencode(const std::string &s) { return s; }

static void walk(const mj::Value &v, int depth) {
	if (depth > 24) return;
	(void)v.is_null();
	(void)v.truthy();
	(void)v.str();
	(void)v.num();
	(void)v.size();
	size_t nk = v.keys.size();
	if (nk > 64) nk = 64;
	for (size_t i = 0; i < nk; i++) {
		(void)v[v.keys[i].c_str()];
		walk(v.vals[i], depth + 1);
	}
	size_t na = v.a.size();
	if (na > 64) na = 64;
	for (size_t i = 0; i < na; i++) walk(v.a[i], depth + 1);
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
	if (size > 65536) return 0;
	std::string s(reinterpret_cast<const char *>(data), size);

	mj::Value v = mj::parse(s);
	walk(v, 0);

	parsed_lyrics apple = paxsenix_apple_parse(s);
	(void)apple.lyrics;
	(void)apple.sync;

	std::string lrc = musixmatch_richsync_to_lrc(s);
	(void)lrc;

	(void)lyricfinder::looks_synced(s);
	(void)lyricfinder::normalize_lrc(s);
	(void)lyricfinder::strip_timestamps(s);
	(void)lyricfinder::clean_title(s);
	(void)lyricfinder::base64_decode(s);
	(void)lyricfinder::html_unescape(s);
	(void)lyricfinder::similarity(s, "fuzz");
	return 0;
}
