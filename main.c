  /*DESCRIPTION:This project is a C-based MP3 metadata reader and editor that works 
                with ID3v1 tags, the standard format used to store song information in MP3 files. 
                The program allows users to view existing metadata, edit individual fields, and 
                even create a new tag if the MP3 file does not already have one.*/

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"types.h"
#include"view.h"
#include"edit.h"


void print_help_menu()
{
    printf("------------------------------------------------------------\n");
    printf("                   MP3 TAG READER / EDITOR\n");
    printf("------------------------------------------------------------\n");
    printf("USAGE:\n");
    printf("  ./mp3_tag_reader -v <filename.mp3>      View tags\n");
    printf("  ./mp3_tag_reader -e <field> <value> <filename.mp3>  Edit tag\n\n");

    printf("-------FIELDS (for edit mode)--------\n");
    printf("  ->Title\n");
    printf("  ->Artist\n");
    printf("  ->Album\n");
    printf("  ->Year\n");
    printf("  ->Comment\n");
    printf("  ->Genre  (0 – 255)\n\n");
    printf("------------------------------------------------------------\n");
}

int main(int argc,char *argv[])
{

  TagInfo tagInfo;
  TagData tagData;

  if(argc < 2)
  {
    printf("Error : Incorrect format of Command Line Arguments.\n");
    printf("INFO : Use \"./mp3_tag_reader --help\" for Help menu.\n");
    return e_failure;
  }

  OperationType op = check_operation_type(argv);

  if(op == e_help)
  {
    print_help_menu();
    return e_success;
  }

  if(op ==e_view)
  {
    if(argc != 3)
    {
      printf("Error : Usage -> ./mp3_tag_reader -v <filename>\n");
      return e_failure;
    }
    if(view_tags(argv[2],&tagInfo,&tagData) == e_success)
    {
      print_tag_data(&tagData);
    }
    else{
      printf("Cannot read Mp3 file.\n");
    }
    return 0;
  }

  if(op == e_edit)
  {
    if(argc != 5)
    {
      printf("Error : Usage -> ./mp3_tag_reader -e <field> <value> <file>\n");
      return e_failure;
    }
    edit_tags(argv[4], argv[2], argv[3]);   // simple
        return 0;
    }

    printf("Error : Unsupported option.\n");
    return e_failure;
}

OperationType check_operation_type(char *argv[])
{
  if(strcmp(argv[1],"--help") == 0) return e_help;
  if(strcmp(argv[1],"-e") == 0) return e_edit;
  if(strcmp(argv[1],"-v") == 0) return e_view;

  return e_unsupported;

}