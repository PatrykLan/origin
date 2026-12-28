/* an episode's still in place of TheTVDB's old picture (core/epstill.h): which pictures are swapped, and for what */
#include "core/epstill.h"
#include <stdio.h>
#include <string.h>

static int failed;
static void still(const char *what, const char *thumb, const char *vid, const char *imdb, int se, int ep,
                  const char *want) {
  char out[256] = "";
  int got = ep_still_for_tvdb(thumb, vid, imdb, se, ep, "w780", out, sizeof out);
  int ok = want ? got && !strcmp(out, want) : !got && !out[0];
  printf("%s %s: \"%s\"\n", ok ? "ok  " : "FAIL", what, out);
  if (!ok)
    failed++;
}

#define OLD "https://artworks.thetvdb.com/banners/episodes/81189/349232.jpg"
int main(void) {
  still("old TVDB picture, IMDb episode id", OLD, "tt0903747:2:5", NULL, 2, 5,
        "https://episodes.metahub.space/tt0903747/2/5/w780.jpg");
  still("the id's numbers win over the meta's", OLD, "tt0903747:2:5", "tt0903747", 9, 9,
        "https://episodes.metahub.space/tt0903747/2/5/w780.jpg");
  still("anime id: the title's imdb_id", OLD, "kitsu:1376:3", "tt0388629", 1, 3,
        "https://episodes.metahub.space/tt0388629/1/3/w780.jpg");
  still("specials are season 0", OLD, "tt0903747:0:1", NULL, 0, 1,
        "https://episodes.metahub.space/tt0903747/0/1/w780.jpg");
  still("TVDB v4 pictures are big already", "https://artworks.thetvdb.com/banners/v4/episode/349232/screencap/1.jpg",
        "tt0903747:2:5", NULL, 2, 5, NULL);
  still("a TVDB poster, not an episode", "https://artworks.thetvdb.com/banners/posters/81189-1.jpg", "tt0903747:2:5",
        NULL, 2, 5, NULL);
  still("another host", "https://image.tmdb.org/t/p/w300/abc.jpg", "tt0903747:2:5", NULL, 2, 5, NULL);
  still("no picture", NULL, "tt0903747:2:5", NULL, 2, 5, NULL);
  still("no IMDb id anywhere", OLD, "kitsu:1376:3", NULL, 1, 3, NULL);
  still("no episode number", OLD, "kitsu:1376:3", "tt0388629", 1, 0, NULL);
  still("no season", OLD, "kitsu:1376:3", "tt0388629", -1, 3, NULL);
  if (failed)
    printf("%d failed\n", failed);
  return failed != 0;
}
