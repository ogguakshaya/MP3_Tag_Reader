#ifndef EDIT_H
#define EDIT_H

#include "types.h"

/* Returns which operation (view/edit/help) the user selected. */
OperationType check_operation_type(char *argv[]);

/* Chooses the correct editing function based on field name. */
Status edit_tags(const char *filename, const char *field, const char *value);

/* Edits only the Title tag in the MP3 file. */
Status edit_title(const char *filename, const char *new_title);

/* Edits only the Artist tag in the MP3 file. */
Status edit_artist(const char *filename, const char *new_artist);

/* Edits only the Album tag in the MP3 file. */
Status edit_album(const char *filename, const char *new_album);

/* Edits only the Year tag (4 characters). */
Status edit_year(const char *filename, const char *new_year);

/* Edits only the Comment tag in the MP3 file. */
Status edit_comment(const char *filename, const char *new_comment);

/* Edits only the Genre field (0–255). */
Status edit_genre(const char *filename, unsigned char new_genre);

/* Writes all ID3v1 tag fields to the MP3 file. */
Status write_tag_data(FILE *fp, const TagData *data);

/* Ensures MP3 contains a TAG block; creates one if missing. */
Status ensure_tag_exists(FILE *fp, TagInfo *info);


#endif /* EDIT_H */
