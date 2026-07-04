#include "mp3_header.h"
#include<stdio.h>		// For printf
#include<stdlib.h>		// For general utilities
#include<string.h>		// For string functions

int validate_cla(int argc, char *argv[], struct MP3 *mp3)		// CLA Validation
{
    if( argc == 1 )			// If no arguments are passed
    {
		printf("------------------------------------------------------------------------------\n");
		printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
		printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
		printf("To get help pass like : ./a.out --help\n");
		printf("------------------------------------------------------------------------------\n");
		return 0;
    }

    if(strcmp(argv[1], "--help") == 0) 		// HELP option
    {
		printf("------------------------------->HELP<-----------------------------------------\n");
		printf("1. -v -> to view mp3 file contents\n");
		printf("2. -e -> to edit mp3 file contents\n");
		printf("\t\t2.1. -t -> to edit song title\n");
		printf("\t\t2.2. -a -> to edit artist name\n");
		printf("\t\t2.3. -A -> to edit album name\n");
		printf("\t\t2.4. -y -> to edit year\n");
		printf("\t\t2.5. -m -> to edit content\n");
		printf("\t\t2.6. -c -> to edit comment\n");
		printf("------------------------------------------------------------------------------\n");
		return 0; 
    }

    if(strcmp(argv[1], "-v") == 0)		// VIEW operation
    {
		if(argc != 3)					// Check argument count
		{
			printf("Usage: ./a.out -v <file.mp3>\n");
			return 0;
		}
		
		char *ext = strrchr(argv[2], '.');				// Check .mp3 extension
		if(ext == NULL || strcmp(ext, ".mp3") != 0)
		{
			printf("Error: Not an MP3 file\n");
			return 0;
		}
		return VIEW;		// Return VIEW macro
    }
    
    // EDIT operation
if(strcmp(argv[1], "-e") == 0)
{
    // Check argument count
    if(argc != 5)
    {
        printf("Usage : ./a.out -e -t/-a/-A/-m/-y/-c <new_text> <file.mp3>\n");

        return 0;
    }

    // Validate edit option
    if(strcmp(argv[2], "-t") != 0 &&
       strcmp(argv[2], "-a") != 0 &&
       strcmp(argv[2], "-A") != 0 &&
       strcmp(argv[2], "-y") != 0 &&
       strcmp(argv[2], "-m") != 0 &&
       strcmp(argv[2], "-c") != 0)
    {
        printf("ERROR : Invalid edit option\n");

        printf("Valid options are:\n");

        printf("-t -> Title\n");
        printf("-a -> Artist\n");
        printf("-A -> Album\n");
        printf("-y -> Year\n");
        printf("-m -> Content\n");
        printf("-c -> Comment\n");

        return 0;
    }

    // Check .mp3 extension
    char *ext = strrchr(argv[4], '.');

    if(ext == NULL || strcmp(ext, ".mp3") != 0)
    {
        printf("Error: Not an MP3 file\n");

        return 0;
    }

    return EDIT;
}
	printf("Invalid option\n");		// Invalid option
	return 0;

}

// ENDIAN CONVERSION
void toggle_endianess(struct MP3 *mp3, int *size)
{
	unsigned char *p = (unsigned char*) size;		// Type casting int address into character pointer
	*size = (p[0] << 24) |
			(p[1] << 16) |
			(p[2] << 8) |
			(p[3]);
}


