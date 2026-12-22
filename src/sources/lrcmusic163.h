#pragma once
#include <deadbeef/deadbeef.h>
#include "../utils.h"

#include <gtk/gtk.h>

#ifdef __cplusplus
#include <vector>
#include <string>


using namespace std;

extern bool syncedlyrics;

struct parsed_lyrics music_163(const string &artist, const string &song);

struct parsed_lyrics music_163_lyrics_downloader(const string &trackid);

vector<string> music_163_get_songs(const string &song, const string &artist);

#endif
