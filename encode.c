#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Encode Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;          //Width stored at offset 18, Height stored right after width
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);  //for width , 4bytes 

    fread(&width, sizeof(int), 1, fptr_image);    //Read the width an int
    //printf("width = %u\n", width);

    fread(&height, sizeof(int), 1, fptr_image);  //Read the height an int
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;  //converting pixel to bits , why 3 means 1pixel=3bytes BMP uses RGB
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");  // Open Src Image file
    
    if (encInfo->fptr_src_image == NULL)  // check Error handling
    {
    	//perror("fopen");
    	fprintf(stderr, "ERROR: File Not Open %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");  // Secret file
   
    if (encInfo->fptr_secret == NULL)  // check Error handling
    {
    	//perror("fopen");
    	fprintf(stderr, "ERROR: File Not Open%s\n", encInfo->secret_fname);

    	return e_failure;
    }
     
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w"); // Stego Image file
   
    if (encInfo->fptr_stego_image == NULL)  // check Error handling
    {
    	//perror("fopen");
    	fprintf(stderr, "ERROR: File Not Open %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    
    return e_success;    // No failure return e_success and 3 files opened successfully
}
    
Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    if(argc < 4 || argc > 5)  //Check aargument count (argc<4 && argc>5)
    {
        printf("Invalid Argument Count For Encoding..! \n Please Enter Correct Way ");
        return e_failure;
    }

    if(strstr(argv[2],".bmp") == NULL)  //Check source file BMP image
    {
        printf(".bmp is not present\n");   //print error msg and exit the code
        return e_failure;
    }
    else  //if it is false , store the srgv[2] into the structure encInfo -> src_image_fname
    {
        printf(".bmp is present\n");
        encInfo->src_image_fname=argv[2];
    }    

    if(strstr(argv[3],".") == NULL)  //check argv[3] has "." or not or check like this -> .txt,.rdx,.jpeg,jpg, etc...
    {
        printf(". txt extension must be in Secret file like this (.txt/.jpg/etc..)\n");   
        return e_failure;
    }
    encInfo->secret_fname=argv[3];
    strcpy( encInfo->extn_secret_file, strchr( encInfo->secret_fname, '.'));
    
    printf("Secert file is set to be : %s \n", encInfo->secret_fname); 
    
    //stego file name
    if(argv[4]==NULL) // check argv[4] is null or not 
    {
        encInfo->stego_image_fname="stego.bmp";  // if yes --> NULL store the 'stego.bmp' into the encInfo -> stego_image_fname;
        return e_success;
    }    
    else
    {
        if(strstr(argv[4],".bmp") == NULL)
        {
            printf(".bmp is not present\n");   // output .bmp is not valid
            encInfo->stego_image_fname="stego.bmp";
        }  
        else
        {
            encInfo->stego_image_fname=argv[4]; //if no -->check argv[4] is not having '.bmp' or not yes -> return 
            printf("Ouput stego file set to: %s\n", encInfo->stego_image_fname);
        }    
        return e_success;
        
    }
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);    // use fseek - to move file pointer to end 
    return ftell(fptr);       // use ftell to find the position of file pointer after finding position return the position
}

Status check_capacity(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_src_image); // move pointer from the benining 
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    uint want_bytes=0; //store local image bytes

    want_bytes = want_bytes+strlen(MAGIC_STRING)* 8;                   // magic string size
    want_bytes = want_bytes + sizeof(int) * 8;                        // extension size int
    want_bytes = want_bytes + strlen(encInfo->extn_secret_file) * 8; // extension characters
    want_bytes = want_bytes + sizeof(long) * 8;                     // secret file size
    want_bytes = want_bytes + encInfo->size_secret_file * 8;       // actual data size in secret file


    if (encInfo->image_capacity >= want_bytes) //check capacity comparison
    {
        return e_success;  // if it is success it will be returning
    }
    else
    {
        printf("Image Does NOT Have a Enough Capacity...!\n");  // if it is not success it will be returning efailure`
        return e_failure;
    } 
        
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);  // returing the pointer postion to frist postion
    char buffer[54];   //To store that 54bytes of header

    if(fread(buffer, 54, 1, fptr_src_image) != 1) // Read 54-byte to buffer from header of source image
    {
        printf(" BMP Header File Is Failed To Read From Source Image\n");
        return e_failure;
    }

     if(fwrite(buffer, 54, 1, fptr_dest_image) != 1) // Write 54-byte from buffer to destination
    {
        printf("BMP Header File Is Failed To Write From Stego Image\n");
        return e_failure;
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int i;          // bit position from size
    int bit;        // stores extracted bit 0 or 1

    for (i = 7; i >= 0; i--)    // Loop runs for 8 bits of one character
    {
        bit = (data >> i) & 1;   //Extract one bit from data MSB to LSB

        image_buffer[7 - i] &= 0xFE;     //Clear LSB of image byte

        image_buffer[7 - i] |= bit;     //Store extracted bit in LSB
    }

    return e_success;
}

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];  //to store the read 8 bytes
   
    for(int i=0; i<size; i++)  //for loop run size times   --> runs 2 times
    {
        if(fread(buffer, 8, 1, fptr_src_image) != 1)  //read 8bytes from fptr_src_image 
        {
            printf("Source Image Is Failed To Read 8 Bytes");
            return e_failure;
        }         

         if(encode_byte_to_lsb(data[i], (char *)buffer) != e_success)  //encode 1 byte of secrect into  8 bytes from fptr_src_image 
        {
            printf("LSB Encoding Failed");
            return e_failure;
        }         

         if(fwrite(buffer, 8, 1, fptr_stego_image) != 1)  //write 8bytes from fptr_src_image 
        {
            printf("Stego Image Is Failed To Write Encoded  Bytes\n");
            return e_failure;
        }
    }
     return e_success;

}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //extension size , secret data size integer 
   // to encode, means instead of 8bit we are encoding 32 bits

    if (encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo -> fptr_src_image, encInfo ->fptr_stego_image) == e_success)
    {
        return e_success;
    }    
    else 
    {
        printf("Magic String Is Failed to Encode");
        return e_failure;
    }    
}

Status encode_size_to_lsb(long size, char *image_buffer)
{
    int i;          // to select bit position from size
    int bit;        // to store extracted bit (0 or 1)

    for (i = 31; i >= 0; i--)   // Loop runs for 32 bits of integer
    {
        bit = (size >> i) & 1; //Take one bit from size (MSB to LSB) - Shifts required bit to last position, & 1 keeps only that bit
        
        image_buffer[31 - i] &= 0xFE;  //Clear the LSB of image byte - 0xFE (11111110) Makes last bit 0 Other bits stay same
        
        image_buffer[31 - i] |= bit;  //Store the extracted bit in LSB , if bit = 1 --> LSB becomes 1 or If bit = 0 --> LSB remains 0
    }

    return e_success;    // Encoding completed successfully
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];  //to store the readed 8 bytes
   
    if(fread(buffer, 32, 1, encInfo->fptr_src_image)!=1) //read 32 bytes from fptr_src_image & store that data into buffer -  fread(buffer,8,1,fptr)
    {
        printf(" BMP Secert File Size Is Failed To Read 32 Bytes \n");
        return e_failure;
    }
    
    if(encode_size_to_lsb(file_size, (char*)buffer)!=e_success) // encode size into  32 bytes 
    {
        printf("Failed to encode secret file size into LSB\n");
        return e_failure;
    }

    if(fwrite(buffer, 32, 1, encInfo->fptr_stego_image)!=1)  //  store that 32bytes of buffer into fptr_stego_image
    {
        printf("Failed to write encoded file size to stego image\n");
        return e_failure;
    }
     
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_success)
        return e_success;
    else
        return e_failure;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[encInfo -> size_secret_file] ;   //buffer size is secret file size
    
    FILE *fp = encInfo->fptr_secret;  //the file pointer at start and then only read data
    if(fp == NULL) 
    {
        printf("Secret file pointer is NULL!\n");
        return e_failure;
    }
    rewind(encInfo->fptr_secret);   // Move secret file pointer to beginning

    if(fread(buffer,encInfo->size_secret_file,1,encInfo->fptr_secret)!=1)  //reading the data from secret file and store it in temporary buffer
    {
        printf("Failed to read secret data \n");
        return e_failure;
    }
    
    if(encode_data_to_image(buffer,encInfo->size_secret_file,encInfo->fptr_src_image, encInfo->fptr_stego_image)!=e_success)  // encode the data into image so call func  encode_data_to_image
    {
        printf("Failed encode secret data to image is failed \n");
        return e_failure;
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;

    while (fread(&buffer, 1, 1, fptr_src) == 1) // Read 1byte from fptr_src & store it in buffer
        fwrite(&buffer, 1, 1, fptr_dest);     //  Write 1byte of buffer into fptr_dest

     return e_success;
        
}

Status do_encoding(EncodeInfo *encInfo)    //Encoding Operation
{
    printf(CYAN"\n>>>>>>> STRARTING ENCODING PROCESS <<<<<<< \n"RESET);

    //1: Open 3 files 
    printf("Open Files : ");
    if (open_files(encInfo) == e_success)  // check condition 3 files open or not
    {
        printf(GREEN"All 3 Files Opened Successfully...\n"RESET);
        //return e_success;
    }
    else 
    {     
        printf(RED"All 3 Files not Opened \n"RESET);  // not open print error message
        return e_failure;
    }

    //Step 2: Check if source image has enough capacity to hide secret data
    printf("Check The Image Capacity Space :  ");
    if (check_capacity(encInfo) == e_success)   // check condition for The Image Capacity Space or not
    {
        printf(GREEN"Yes, Source Image Has Enough Space To Secret Data... \n"RESET);
        //return e_success; //d
    }    
    else 
    {
        printf("No Enough Space To Hide Secret Data\n");  // not open print error message
        return e_failure;
    }

    //Step 3: Copy header of .bmp file (first 54 bytes)
    printf("Copying The Image Header : ");
    if (copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)  // check condition for Copying The Image Header or not
    {
        printf(GREEN"Header Of .BMP Is Copied Successfully....\n"RESET);
        //return e_success; //d
    }
    else
    {
        printf(RED"Header Of .BMP Ss Not Copied\n"RESET);  // not open print error message
        return e_failure;
    }

    //Step 4: Encode magic string
    printf("Encode Magic String : ");
    if (encode_magic_string(MAGIC_STRING,encInfo) == e_success)  // check condition for Encode Magic String encoded or not
    {
        printf(GREEN" Magic String Is Encoded Successfully...\n"RESET);
        //return e_success;
    }    
    else
    {
        printf(RED"Error :-Magic String Is Failed To Encode\n"RESET);  // not open print error message
        return e_failure;
    }    

    //step5 : Encode secret file extension
    printf("Encode Secret File Extenstion : ");   
    if(encode_secret_file_extn(strchr(encInfo->secret_fname,'.'),encInfo)==e_success)   // check condition for Encode Secret File Extenstion or not
    {
        printf(GREEN"Secret File Extension Is Encoded Successfully...\n"RESET);
        //return e_success; //d
    }
    else 
    {
        printf(RED"Secret File Extension Is Not Encoded\n"RESET); // not open print error message
        return e_failure;
    }
    
    //step6 : Encode secret file size into image 
    printf("Encode Secret File Size Into Image : ");
    if (encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_success)   // check condition for Encode Secret File Size Into Image or not
    {
        printf(GREEN"Secret File Size Encoded Successfully...\n"RESET);
        //return e_success; //d
    }    
    else
    {
        printf(RED"Secret File Size Is Not Encode\n"RESET);  // not open print error message
        return e_failure;
    }

    //7 : Encode secrete File data
    printf("Encode Secret File Data : ");
    if (encode_secret_file_data(encInfo) == e_success)     // check condition for Encode Secret File Data or not
    {
        printf(GREEN"Secret File Data Is Encoded Successfully...\n"RESET);
        //return e_success; //d
    }    
    else
    {
        printf(RED"Error:- Encoding Of Secret File Data\n"RESET); // not open print error message
        return e_failure;
    }

    //8 : Copy remaining image 
    printf("Copying Remaining Image Data : ");
    if (copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) ==  e_success)   // check condition for Copying Remaining Image Data or not
    {
        printf(GREEN"Copied Remaining Imgage Data Successfully...\n"RESET);
        //return e_success; //d
    }    
    else
    {
        printf(RED"Error:- Copying Remaining Image Data"RESET); // not open print error message
        return e_failure;
    }

    fclose(encInfo->fptr_src_image);  //closing both source and destination files
    fclose(encInfo->fptr_stego_image);


    return e_success;
}



