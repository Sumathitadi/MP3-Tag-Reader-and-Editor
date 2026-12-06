
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* Open the stego image and output file */
Status open_files_decode(DecodeInfo *decInfo)
{

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("Error opening stego image");
        return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if (decInfo->fptr_output == NULL)
    {
        perror("Error opening output file");
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
        return e_failure;
    }

    printf("Files opened successfully.\n");
    return e_success;
}

/* Read one byte from the image and decode its LSBs */
Status decode_byte_from_lsb(char *data, char *byte)
{
    int i;
    unsigned char value=0;

    for (i = 0; i < 8; i++)
    {
        value = value|((data[i] & 1)<<i);
    }
    *byte=value;
    return e_success;
}

/* Decode a string from the image */
Status decode_string_from_image(char *data, char *str, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        if (decode_byte_from_lsb(data + (i * 8), &str[i]) != e_success)
        {
            return e_failure;
        }
    }

    str[size] = '\0';
    return e_success;
}

/* Decode an integer from the image */
Status decode_int_from_lsb(char *data, int *value)
{
    int i;
    unsigned int result=0;

    for (i = 0; i < 32; i++)
    {
        result=result|((unsigned int)(data[i]&1)<<i);
    }
    *value=(int)result;

    return e_success;
}

/* Decode secret file data and write it to the output file */
Status decode_secret_file_data(DecodeInfo *decInfo, int size)
{
    int i;
    char data[8];
    char ch;

    for (i = 0; i < size; i++)
    {
        if (fread(data, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            printf("ERROR: Unable to read image data.\n");
            return e_failure;
        }

        decode_byte_from_lsb(data, &ch);

        if (fwrite(&ch, 1, 1, decInfo->fptr_output) != 1)
        {
            printf("ERROR: Unable to write output data.\n");
            return e_failure;
        }
    }

    return e_success;
}

/* Main decoding process */
Status do_decoding(DecodeInfo *decInfo)
{
    char magic_string[strlen(MAGIC_STRING) + 1];
    char extn[10];
    char data[32];
    int extn_size;
    int file_size;

    printf("Starting decoding...\n");

    if (open_files_decode(decInfo) != e_success)
    {
        goto failure;
    }

    /* Skip the 54-byte BMP header */
    if (fseek(decInfo->fptr_stego_image, 54L, SEEK_SET) != 0)
    {
        perror("ERROR: Unable to skip BMP header");
        goto failure;
    }

    printf("BMP header skipped successfully.\n");

    /* Decode and verify the magic string */
    if (fread(data, 1, strlen(MAGIC_STRING) * 8,
               decInfo->fptr_stego_image) != strlen(MAGIC_STRING) * 8)
    {
        printf("ERROR: Unable to read magic string data.\n");
        goto failure;
    }

    if (decode_string_from_image(data, magic_string,strlen(MAGIC_STRING)) != e_success)
    {
        goto failure;
    }

    if (strcmp(magic_string, MAGIC_STRING) != 0)
    {
        printf("ERROR: Magic string does not match.\n");
        goto failure;
    }

    printf("Magic string verified successfully.\n");

    /* Decode the secret file extension size */
    if (fread(data, 1, 32, decInfo->fptr_stego_image) != 32)
    {
        printf("ERROR: Unable to read extension size.\n");
        goto failure;
    }

    if (decode_int_from_lsb(data, &extn_size) != e_success)
    {
        goto failure;
    }

    if (extn_size <= 0 || extn_size >= (int)sizeof(extn))
    {
        printf("ERROR: Invalid extension size.\n");
        goto failure;
    }

    /* Decode the secret file extension */
    if (fread(data, 1, extn_size * 8, decInfo->fptr_stego_image)
        != (size_t)(extn_size * 8))
    {
        printf("ERROR: Unable to read file extension.\n");
        goto failure;
    }

    if (decode_string_from_image(data, extn, extn_size) != e_success)
    {
        goto failure;
    }

    printf("Secret file extension decoded: %s\n", extn);

    /* Decode the secret file size */
    if (fread(data, 1, 32, decInfo->fptr_stego_image) != 32)
    {
        printf("ERROR: Unable to read secret file size.\n");
        goto failure;
    }

    if (decode_int_from_lsb(data, &file_size) != e_success)
    {
        goto failure;
    }

    if (file_size < 0)
    {
        printf("ERROR: Invalid secret file size.\n");
        goto failure;
    }

    printf("Secret file size: %d bytes\n", file_size);

    /* Decode the secret file contents */
    if (decode_secret_file_data(decInfo, file_size) != e_success)
    {
        goto failure;
    }

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_output = NULL;

    printf("Decoding completed successfully.\n");
    return e_success;

failure:
    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
    }

    if (decInfo->fptr_output != NULL)
    {
        fclose(decInfo->fptr_output);
        decInfo->fptr_output = NULL;
    }

    printf("ERROR: Decoding failed.\n");
    return e_failure;
}
