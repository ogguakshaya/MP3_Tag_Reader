#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

typedef enum
{
    e_success,
    e_failure
} Status;

/* Structure to store MP3 file info */
typedef struct
{
    char *filename;      // mp3 file (input)
    FILE *fptr;   // file pointer
    char header[128];      
} TagInfo;

/* Structure to store ID3 tag data */
typedef struct
{
    char title[31];
    char artist[31];
    char album[31];
    char year[5];
    char comment[31];
    char genre;
} TagData;

typedef enum
{
    e_help,
    e_view,
    e_edit,
    e_unsupported
} OperationType;


#endif
