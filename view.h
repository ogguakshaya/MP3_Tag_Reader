#ifndef VIEW_H
#define VIEW_H

#include "types.h"

/* Returns the operation type based on the command-line argument. */
OperationType check_operation_type(char *argv[]);

/* Reads all MP3 tag fields and stores them in structures. */
Status view_tags(const char *filename, TagInfo *taginfo, TagData *tagdata);

/* Checks whether the MP3 contains an ID3v1 TAG at the end. */
Status read_tag_info(FILE *fp, TagInfo *taginfo);

/* Reads all ID3v1 tag fields (title, artist, album, etc.). */
Status read_tag_data(FILE *fp, TagData *tagdata);

/* Prints all extracted MP3 tag values in readable format. */
void print_tag_data(const TagData *tagdata);

#endif /* VIEW_H */
