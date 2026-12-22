#pragma once
#include <deadbeef/deadbeef.h>
#include "../utils.h"

#include <gtk/gtk.h>

#ifdef __cplusplus
#include <vector>
#include <string>


using namespace std;

extern bool syncedlyrics;

struct parsed_lyrics lrclib(const string &artist, const string &song, const string &album);

struct parsed_lyrics lrclib_lyrics_downloader(const string &trackid);

vector<string> lrclib_get_songs(const string &song, const string &artist, const string &album, int duration);

#endif
