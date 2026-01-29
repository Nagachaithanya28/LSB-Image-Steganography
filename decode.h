//Declaration File of Decode Files
#ifndef DECODE_H 
#define DECODE_H 

#include "types.h" // Contains user defined types  like  OperationType ,uint are defined in types.h

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    char *output_secret_fname;       /* Output Secret File Info */
    FILE *output_fptr_secret;       
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];  //temporary buffer Holds 1 character at a time,to do operation on secret data
    long size_secret_file;                 //stores total secret file size Needed during decoding

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;     //file pointer to encoded image

} DecodeInfo;


/* Decoding function prototype */

OperationType check_operation_type(char *argv[]);  /* Check operation type */

Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo);  /* Read and validate decode args from argv */

Status do_decoding(DecodeInfo *decInfo);  /* Perform the decoding */


Status open_stego_file(DecodeInfo *decInfo);    /* Get File pointers for i/p and o/p files */

Status rdx_bmp_header(FILE *fptr_stego_image);  



Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);  /* Store Magic String */

Status decode_secret_file_extn(DecodeInfo *decInfo);  /* decode secret file extenstion */


Status decode_secret_file_size(DecodeInfo *decInfo);  /* decode secret file size */

Status decode_secret_file_data(DecodeInfo *decInfo);  /* decode secret file data*/


Status decode_data_from_image(const char *data, int size, FILE *fptr_stego_image); /* Decode function, which does the real encoding */

Status decode_byte_from_lsb(char *data, char *image_buffer); /* decode a byte into LSB of image data array */

Status decode_size_from_lsb(long *data, char *image_buffer); // decode a 32-bit integer file size or extension size into 32 image bytes

#endif
