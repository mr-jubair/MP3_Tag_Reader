/* 
   Name: N.S.Mahammed Jubair
   Date: 09/05/2026

   Project Description:
         The MP3 Tag Reader & Editor is a C-based console application designed to read and modify metadata information 
         stored inside MP3 audio files using ID3v2 tags. The project provides an easy command-line interface to view 
         and edit important audio details such as title, artist, album, year, content type, and comments.

      This application supports the following key functionalities:

      1. View MP3 Tag Details:

         - Reads metadata information from MP3 files.
         - Displays Title, Artist, Album, Year, Content, and Comment tags.
         - Verifies whether the file is a valid MP3 file using the ID3 identifier.
         - Converts big-endian frame sizes into little-endian format for processing.

      2. Edit MP3 Tag Details:

         - Allows modification of existing MP3 tag contents.
         - Supports editing of:
               * Title
               * Artist
               * Album
               * Year
               * Content Type
               * Comment
         - Updates only the selected tag without affecting other data.
         - Uses a temporary duplicate file to safely rewrite updated contents.

      3. Command Line Argument Validation:

         - Validates the number of arguments passed.
         - Verifies valid operation modes:
               * -v  -> View mode
               * -e  -> Edit mode
         - Checks valid edit options:
               * -t  -> Title
               * -a  -> Artist
               * -A  -> Album
               * -y  -> Year
               * -m  -> Content
               * -c  -> Comment
         - Ensures only valid .mp3 files are processed.

      4. File Handling Operations:

         - Opens MP3 files in binary mode for accurate processing.
         - Reads and writes ID3v2 frames safely.
         - Performs endian conversion during frame size handling.
         - Removes old files and renames updated temporary files automatically.

      5. Memory Management and Error Handling:

        - Dynamically allocates memory for frame contents.
        - Handles memory allocation failures properly.
        - Displays meaningful error messages for invalid files and arguments.
        - Prevents corruption of MP3 files during editing operations.

      6. User-Friendly Console Output:

        - Displays formatted view and edit menus.
        - Prints successful operation messages clearly.
        - Provides help instructions using:
                ./a.out --help
*/

#include "mp3_header.h"

int main(int argc, char *argv[])
{
    
   struct MP3 mp3;     // Structure variable declaration to store MP3 details
    
   int ret = validate_cla(argc, argv, &mp3);    // Function call for CLA validation
   
   if(ret == VIEW)                        // If user selects VIEW option  
   {
      mp3.mp3_filename = argv[argc-1];    // Store mp3 filename into structure
	   view(&mp3, argc, argv);             // Function call to display mp3 tag details
   }
   else if(ret == EDIT)                   // If user selects EDIT option
   {
      mp3.mp3_filename = argv[argc-1];    // Store mp3 filename into structure
      edit(&mp3, argc, argv);             // Function call to edit mp3 tag details
   }
   else                                   // If invalid arguments are passed
      printf("Invalid input\n");

   return 0;
}
