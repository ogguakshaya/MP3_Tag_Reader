#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "edit.h"

/* --------------------------------------------------------------------
   edit_tags()
   - This function decides which tag the user wants to edit.
   - Uses if/else → assigns a number → uses switch-case.
-------------------------------------------------------------------- */
Status edit_tags(const char *filename, const char *field, const char *value)
{
    int choice = 0;

    if (strcmp(field, "-t") == 0)
        choice = 1;
    else if (strcmp(field, "-a") == 0)
        choice = 2;
    else if (strcmp(field, "-A") == 0)
        choice = 3;
    else if (strcmp(field, "-y") == 0)
        choice = 4;
    else if (strcmp(field, "-c") == 0)
        choice = 5;
    else if (strcmp(field, "-g") == 0)
        choice = 6;  
    else
    {
        printf("Error: Unknown field '%s'\n", field);
        return e_failure;
    }

    /* Now choose the correct function */
    switch (choice)
    {
        case 1: return edit_title(filename, value);
        case 2: return edit_artist(filename, value);
        case 3: return edit_album(filename, value);
        case 4: return edit_year(filename, value);
        case 5: return edit_comment(filename, value);
        case 6: return edit_genre(filename, (unsigned char)atoi(value));
    }

    return e_failure;
}

/* --------------------------------------------------------------------
   ensure_tag_exists()
   - Checks if last 128 bytes contain "TAG".
   - If not found → writes a new TAG block.
-------------------------------------------------------------------- */
Status ensure_tag_exists(FILE *fp, TagInfo *info)
{
    char header[4];

    fseek(fp, -128, SEEK_END);
    fread(header, 1, 3, fp);
    header[3] = '\0';

    if (strcmp(header, "TAG") == 0)
    {
        return e_success;  // tag already exists
    }

    // Create new tag
    printf("No TAG found, creating new ID3v1 tag...\n");

    fseek(fp, 0, SEEK_END);
    fwrite("TAG", 1, 3, fp);

    // Write empty placeholders
    char empty[30] = {0};
    char emptyYear[4] = {0};
    unsigned char genre = 0;

    fwrite(empty, 1, 30, fp);
    fwrite(empty, 1, 30, fp);
    fwrite(empty, 1, 30, fp);
    fwrite(emptyYear, 1, 4, fp);
    fwrite(empty, 1, 30, fp);
    fwrite(&genre, 1, 1, fp);


    return e_success;
}

/* --------------------------------------------------------------------
   write_tag_data()
   - Writes all ID3v1 data fields to file AFTER "TAG" header.
-------------------------------------------------------------------- */
Status write_tag_data(FILE *fp, const TagData *data)
{
    fwrite(data->title,   1, 30, fp);
    fwrite(data->artist,  1, 30, fp);
    fwrite(data->album,   1, 30, fp);
    fwrite(data->year,    1, 4,  fp);
    fwrite(data->comment, 1, 30, fp);
    fwrite(&data->genre,  1, 1,  fp);

    return e_success;
}


/* --------------------------------------------------------------------
   Helper function to load existing tag data
-------------------------------------------------------------------- */
static void load_tag(FILE *fp, TagData *data)
{
    fseek(fp, -125, SEEK_END); // Skip TAG (3 bytes)

    fread(data->title,   1, 30, fp);
    fread(data->artist,  1, 30, fp);
    fread(data->album,   1, 30, fp);
    fread(data->year,    1, 4,  fp);
    fread(data->comment, 1, 30, fp);
    fread(&data->genre,  1, 1,  fp);
}


/* --------------------------------------------------------------------
   EDIT FUNCTIONS (each edits only one field)
-------------------------------------------------------------------- */

Status edit_title(const char *filename, const char *new_title)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    memset(data.title, 0, 30);
    strncpy(data.title, new_title, 30);

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Title updated successfully.\n");
    return e_success;
}

Status edit_artist(const char *filename, const char *new_artist)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    memset(data.artist, 0, 30);
    strncpy(data.artist, new_artist, 30);

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Artist updated successfully.\n");
    return e_success;
}

Status edit_album(const char *filename, const char *new_album)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    memset(data.album, 0, 30);
    strncpy(data.album, new_album, 30);

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Album updated successfully.\n");
    return e_success;
}

Status edit_year(const char *filename, const char *new_year)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    memset(data.year, 0, 4);
    strncpy(data.year, new_year, 4);

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Year updated successfully.\n");
    return e_success;
}

Status edit_comment(const char *filename, const char *new_comment)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    memset(data.comment, 0, 30);
    strncpy(data.comment, new_comment, 30);

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Comment updated successfully.\n");
    return e_success;
}

Status edit_genre(const char *filename, unsigned char new_genre)
{
    FILE *fp = fopen(filename, "r+b");
    if (!fp) return e_failure;

    TagData data;
    ensure_tag_exists(fp, NULL);

    load_tag(fp, &data);

    data.genre = new_genre;

    fseek(fp, -125, SEEK_END);
    write_tag_data(fp, &data);

    fclose(fp);
    printf("Genre updated successfully.\n");
    return e_success;
}

