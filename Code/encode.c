#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

Status read_and_validate_encode_args(char *argv[], int argc,
                                     EncodeInfo *encInfo)
{
    // Check source BMP file
    if (argc <= 2 || argv[2] == NULL)
    {
        printf("Source file missing\n");
        return e_failure;
    }
    else if (strstr(argv[2], ".bmp") != NULL)
    {
        printf("Source file is correct\n");
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Source file is incorrect\n");
        return e_failure;
    }

    // Check secret TXT file
    if (argc <= 3 || argv[3] == NULL)
    {
        printf("Secret file missing\n");
        return e_failure;
    }
    else if (strstr(argv[3], ".txt") != NULL)
    {
        printf("Secret file is correct\n");
        encInfo->secret_fname = argv[3];
    }
    else
    {
        printf("Secret file is incorrect\n");
        return e_failure;
    }

    // Check optional stego BMP file
    if (argc <= 4 || argv[4] == NULL)
    {
        printf("Stego file missing\n");
        printf("Default: store in stego.bmp\n");
        encInfo->stego_image_fname = "stego.bmp";
    }
    else if (strstr(argv[4], ".bmp") != NULL)
    {
        printf("Stego file is correct\n");
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        printf("Stego file is incorrect\n");
        return e_failure;
    }

    return e_success;
}



/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    
}


/* Get file pointers for input and output files */
Status open_files(EncodeInfo *encInfo)
{
    // Open source BMP file in read mode
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        printf("Error: Unable to open source image\n");
        return e_failure;
    }

    // Open secret file in read mode
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");

    if (encInfo->fptr_secret == NULL)
    {
        printf("Error: Unable to open secret file\n");
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
        return e_failure;
    }

    // Open stego image in write mode
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        printf("Error: Unable to create stego image\n");
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;

        return e_failure;
    }

    printf("All files opened successfully\n");

    return e_success;
}



/* Check capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    if (encInfo == NULL || encInfo->fptr_src_image == NULL ||
        encInfo->fptr_secret == NULL)
    {
        printf("Error: File cant be found\n");
        return e_failure;
    }

    // Get source image capacity
    encInfo->image_capacity = get_image_size_for_bmp(
        encInfo->fptr_src_image);

    // Get secret file size
    fseek(encInfo->fptr_secret, 0, SEEK_END);
    encInfo->size_secret_file = ftell(encInfo->fptr_secret);

    if (encInfo->size_secret_file < 0)
    {
        printf("Error: Unable to determine secret file size\n");
        return e_failure;
    }

    // Check whether image can store the secret file
    if (encInfo->image_capacity >=
        (long)encInfo->size_secret_file * 8)
    {
        printf("Image has sufficient capacity\n");
        return e_success;
    }
    else
    {
        printf("Error: Image does not have sufficient capacity\n");
        return e_failure;
    }
}