#include <stdio.h>
#include<string.h>
#include "decode.h"
#include "encode.h"
#include "types.h"
#include "common.h"


OperationType check_operation_type(char *argv[]) //Checks whether the user selected encoding (-e) or decoding (-d).
{
    if(strcmp(argv[1],"-e")==0)   //strcmp return 0 if equal , Non-zero if not equal
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])    //Entry point of the program
{
    EncodeInfo encInfo;   //Structure to store all encoding-related info
    DecodeInfo decInfo;   //Structure to store all decoding-related info

    if (argc < 2)
    {
    	printf("ERROR: No operation provided...! ");
    	return e_failure;
    }

    int result = check_operation_type(argv);
    if(result == e_encode)  //encode operation
    {
        printf(MAGENTA">>>>>>>>>> YOU SELECTED ENCODING OPERATION <<<<<<<<<<\n"RESET);
        if (read_and_validate_encode_args(argc,argv,&encInfo) == e_success)
        {
            //printf("Reading and validation of Arguments done Successfully \n");
            if(do_encoding(&encInfo) == e_success)
            {
                printf(YELLOW">>>>>>>>>>>> Encoding Completed Successfully...! \n"RESET);
            }
            else
            {
                printf(RED"ERROR: Encoding Failed...!\n"RESET);
            }
        }
        else
        {
            printf(RED"ERROR: Ivalid Encoding Arguments...!\n"RESET);
        }
    	
    }
    else if (result == e_decode)  //decode operation
    {
        printf(MAGENTA">>>>>>>> YOU SELECTED DECODING OPERATION <<<<<<<<<<\n"RESET);
        if(read_and_validate_decode_args(argc,argv,&decInfo) == e_success)
        {
            if(do_decoding(&decInfo) == e_success)
            {
                printf(YELLOW">>>>>>>>>> Decoding Completed Successfully...!\n"RESET);
            }
            else
            {
                printf(RED"ERROR: Decoding Failed..!\n"RESET);
            }
        }
        else
        {
            printf(RED"ERROR: Invalid Decoding Arguments...!\n"RESET);
        }
    }
    else
    {
        printf(RED"ERROR: Unsupported operation '%s'\n"RESET,argv[1]);
        printf("Use -e for Encoding and -d for Decoding\n");
        return e_failure;
    }

    return e_success;
}
/*
EncodeInfo encInfo;
    uint img_size;

    // Fill with sample filenames
    encInfo.src_image_fname = "beautiful.bmp";
    encInfo.secret_fname = "secret.txt";
    encInfo.stego_image_fname = "stego_img.bmp";

    // Test open_files
    if (open_files(&encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    printf("INFO: Image size = %u\n", img_size);

    return 0; */
