// Decode Function Defenesions
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "types.h"

char str[50];  
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    if(!(argc == 3 || argc == 4))  //Check condition (argc<3 && argc>4) if it
    {
        printf("Enter The Arguments Correctly...! \n");
        return e_failure; 
    }

    if(strstr(argv[2],".bmp") == NULL)  //Check source file BMP image
    {
        printf(".BMP Is Not Present \n");   //print error msg and exit the code
        return e_failure;
    }
    else  //if it is false , store the srgv[2] into the structure encInfo -> src_image_fname
    {
        decInfo->stego_image_fname=argv[2];
        printf(".BMP Extn Is Present In : %s\n", decInfo->stego_image_fname);
    }
    
    if(argv[3]==NULL) // check argv[3] is null or not 
    {
        printf("Creating Output.txt \n");
        decInfo->output_secret_fname="output.txt";  // if yes --> NULL store the 'output.txt' into the decInfo->output_secrect_fname
        return e_success;
    }

    if(strstr(argv[3],".txt") != NULL)  //check argv[3] has "." or not or check like this -> .txt,.rdx,.jpeg,jpg, etc...
    {
        printf(".txt Is Present...\n");
        decInfo->output_secret_fname=argv[3];   
        //return e_failure;
    }
    else
    {
        decInfo->output_secret_fname=argv[3]; 
    }
    return e_success;
}

Status open_stego_file(DecodeInfo *decInfo)  // function defenesion to open stego file
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");  // Open Stego Image file in reading mode
    
    if (decInfo->fptr_stego_image == NULL)  // check Error handling
    {
    	//perror("fopen");
    	printf("ERROR: Not Open Stego Image File %s\n", decInfo->stego_image_fname);

    	return e_failure;  // returning
    }
    return e_success;

}

Status rdx_bmp_header(FILE *fptr_stego_image)  // function defenesion to skip bmp header
{
    if(fseek(fptr_stego_image, 54, SEEK_SET) != 0) // skip 54-byte to buffer from header of stego image
    {
        printf("Failed To Skip BMP Header From Stego Mmage\n");
        return e_failure;
    }
    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)  /* Store Magic String */
{
    char ch; char buffer[8]; char temp[20];
    int length= strlen(magic_string);
    
    for(int i=0; i<length; i++)  // loop run until length
    {
        if(fread(buffer, 8, 1, decInfo->fptr_stego_image )!=1)  // read 8 bytes buffer from stego image
        {
            printf("Magic String Failed To Read 8 bytes");  // error message
            return e_failure;
        }

        if(decode_byte_from_lsb (&ch, buffer)!=e_success)  // check condition
        {
            printf("Magic String Failed To Decode Bytes From LSB Side\n"); // error message
            return e_failure;
        }
        
        temp[i]=ch;
        if(ch != magic_string[i])
        {
            printf(" Not a valid Stego Image ");
            return e_failure;
        }
    }
    temp[length]='\0';  // null termineting 
    return e_success;  //returning
}

Status decode_secret_file_extn(DecodeInfo *decInfo)  /* decode secret file extenstion */
{
     char ch; char buffer[8];
    int i;
    
    for(i=0; i < MAX_FILE_SUFFIX; i++)  // run loop until maxfilesuffix 
    {
        if(fread(buffer, 8, 1, decInfo->fptr_stego_image )!=1)  // read 8 bytes buffer from stego image
        {
            printf("Decode Extension Is Failed To Read 8 Bytes");
            return e_failure;
        }

        if(decode_byte_from_lsb (&ch, buffer)!=e_success)  //check characters
        {
            printf("Failed to decode bytes for extension");
            return e_failure;
        }
        decInfo->extn_secret_file[i]=ch;  

    }
    decInfo->extn_secret_file[i]='\0'; //null string termineting
    return e_success;
}


Status decode_secret_file_size(DecodeInfo *decInfo)  /* decode secret file size */
{
    char buffer[32];  //to store the readed 8 bytes
    long size=0;
   
    if(fread(buffer, 32, 1, decInfo->fptr_stego_image)!=1) //read 32 bytes from decInfo->fptr_stego_image & store that data into buffer -  fread(buffer,8,1,fptr)
    {
        printf("Secret BMP File Size Decode Failed To Read 32 Bytes \n");
        return e_failure;
    }
    
    if(decode_size_from_lsb(&size, buffer)!=e_success) // decode size into  32 bytes 
    {
        printf("Failed to decode secret file size into LSB\n");
        return e_failure;
    }

    decInfo->size_secret_file = size;

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo) /* decode secret file data*/
{
    decInfo->output_fptr_secret = fopen(decInfo->output_secret_fname,"w");   //buffer size is secret file size oprn in write mode
    
    if(decInfo->output_fptr_secret  == NULL) // check equal to null or not
    {
        printf("Error : not open file \n");
        return e_failure;
    }

    char buffer[8]; //to store the readed 8 bytes
    char ch;

    for(int i=0; i <  decInfo->size_secret_file; i++) //loop run until all charcters of secret file
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image); // read 8 bytes from stego image
        decode_byte_from_lsb (&ch, buffer);            // Decode 1 character from those 8 bytes
        fputc(ch, decInfo->output_fptr_secret);       // Write decoded character to output file
    }
    return e_success;
}

Status decode_byte_from_lsb(char *data, char *image_buffer) /* decode a byte into LSB of image data array */
{
    char ch =0;

    for (int i = 0; i<8; i++)   // Loop runs for 8 bits of integer
    {
       char bit =image_buffer[i] & 1;  // extract LSB (0 or 1)
       ch = (ch<<1) | bit;
    }
    *data = ch; // // store decoded character        
    return e_success;    
}

Status decode_size_from_lsb(long *data, char *image_buffer) // decode a 32-bit integer file 
{
    long value =0;

    for (int i = 0; i<32; i++)   // Loop runs for 32 bits of integer
    {
        long bit =image_buffer[i] & 1; 
        value = (value<<1) | bit;
    }
    *data = value; // return decode size         
    return e_success;    
}

Status do_decoding(DecodeInfo *decInfo)    //Decoding Operation
{
    printf(CYAN"\n>>>>>> STRARTING DECODING PROCESS <<<<<<<< \n"RESET);

    //1: Open 3 files 
    printf("Open Files : ");
    if (open_stego_file(decInfo) == e_success) // check 3 files open or not
    {
        printf(GREEN"All 3 Files Opened Successfully...\n"RESET);
        //return e_success;
    }
    else 
    {     
        printf(RED"All 3 Files Does Not Open \n"RESET);  // not open print error message
        return e_failure;
    }

    //2: skip BMP Header
    printf("Skip BMP Header file : ");
    if (rdx_bmp_header(decInfo->fptr_stego_image) == e_success)  // check condition for skip bmp header
    {
        printf(GREEN"Header Of .BMP Is Skip Successfully...\n"RESET);
        //return e_success;
    }    
    else 
    {
        printf(RED"Failed To Skip BMP Header File...\n"RESET);  // not open print error message
        return e_failure;
    }

    //3: decode magic string
    printf("Decode Magic String : ");
    if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)   // check condition for magic string
    {
        printf(GREEN"Magic String Is Decoded Successfully...\n"RESET);
        //return e_success; //d
    }
    else
    {
        printf(RED"Error:- Failed Decoding Magic String "RESET); // not open print error message
        return e_failure;
    }

    //4: decode secret file extension
    printf("Decode Secret File Extenstion : ");
    if (decode_secret_file_extn(decInfo) == e_success)   // check condition for decode secret file extension
    {
        printf(GREEN"File Extension Is Decoded Successfully...\n"RESET);
        //return e_success;
    }    
    else
    {
        printf(RED"File Extension Is Failed To Decode\n"RESET); // not open print error message
        return e_failure;
    }

    //5 : Decode secret file size into image 
    printf("Decode Secret File Into Image : ");
    if (decode_secret_file_size(decInfo) == e_success)  // check condition for decode secret file into image
    {
        printf(GREEN"Secret File Size Decode Successfully...\n"RESET);
        //return e_success; //d
    }    
    else
    {
        printf(RED"Secret File Size Is Failed To Decode\n"RESET); // not open print error message
        return e_failure;
    }

    //6 : decode the actual secrete File data
    printf("Decode Actual Secret File Data : ");   // check condition for decode the actual secrete File data
    if (decode_secret_file_data(decInfo) == e_success)   
    {
        printf(GREEN"Actual Secret File Data Is Decode Successfully...\n"RESET);
        //return e_success; //d
    }    
    else
    {
        printf(RED"Error:- Failed To Decode Of Actual Secret File data...!\n"RESET); // not open print error message
        return e_failure;
    }

    fclose(decInfo->fptr_stego_image); //closing both source and destination files
    fclose(decInfo->output_fptr_secret);
    
    return e_success;
}



