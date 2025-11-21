#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"types.h"
#include"view.h"
#include"edit.h"



/*-------------------------------------------------------------*
 *  Read MP3 tags from the file
 *-------------------------------------------------------------*/
Status view_tags(const char *filename, TagInfo *taginfo, TagData *tagdata)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Error: Cannot open %s\n", filename);
        return e_failure;
    }

    if (read_tag_info(fp, taginfo) == e_failure)
    {
        fclose(fp);
        return e_failure;
    }

    if (read_tag_data(fp, tagdata) == e_failure)
    {
        fclose(fp);
        return e_failure;
    }

    fclose(fp);
    return e_success;
}

/*-------------------------------------------------------------*
 *  Reads the TAG header ("TAG" string at last 128 bytes)
 *-------------------------------------------------------------*/
Status read_tag_info(FILE *fp, TagInfo *taginfo)
{
    fseek(fp, -128, SEEK_END);

    fread(taginfo->header, 1, 3, fp);
    taginfo->header[3] = '\0';

    if (strcmp(taginfo->header, "TAG") != 0)
    {
        printf("Error: MP3 does not contain ID3v1 tag.\n");
        return e_failure;
    }
    return e_success;
}

/*-------------------------------------------------------------*
 *  Read the actual metadata fields
 *-------------------------------------------------------------*/
Status read_tag_data(FILE *fp, TagData *tagdata)
{
    /* Title (30 bytes) */
    fread(tagdata->title, 1, 30, fp);
    tagdata->title[30] = '\0';

    // /* Movie_name (30 bytes) */
    // fread(tagdata->movie, 1, 30, fp);
    // tagdata->movie[30] = '\0';

    /* Artist (30 bytes) */
    fread(tagdata->artist, 1, 30, fp);
    tagdata->artist[30] = '\0';

    /* Album (30 bytes) */
    fread(tagdata->album, 1, 30, fp);
    tagdata->album[30] = '\0';

    /* Year (4 bytes) */
    fread(tagdata->year, 1, 4, fp);
    tagdata->year[4] = '\0';

    /* Comment (30 bytes) */
    fread(tagdata->comment, 1, 30, fp);
    tagdata->comment[30] = '\0';

    /* Genre (1 byte) */
    fread(&tagdata->genre, 1, 1, fp);

    return e_success;
}

/*-------------------------------------------------------------*
 *  Print all tag data
 *-------------------------------------------------------------*/
void print_tag_data(const TagData *tagdata)
{
    printf("\n--------------- MP3 TAG INFORMATION ----------------\n");
    printf("Title    : %s\n", tagdata->title);
    // printf("Movie_name : %s\n",tagdata->movie);
    printf("Artist   : %s\n", tagdata->artist);
    printf("Album    : %s\n", tagdata->album);
    printf("Year     : %s\n", tagdata->year);
    printf("Comment  : %s\n", tagdata->comment);
    printf("Genre    : %d\n", tagdata->genre);
    printf("----------------------------------------------------\n\n");
}


