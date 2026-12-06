
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function declaration */
Status encode_int_to_lsb(int data, FILE *fptr_src, FILE *fptr_stego);

/* Get image size from BMP header */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    // Move to the width information in BMP header
    if (fseek(fptr_image, 18, SEEK_SET) != 0)
        return 0;

    // Read image width and height
    if (fread(&width, sizeof(width), 1, fptr_image) != 1)
        return 0;

    if (fread(&height, sizeof(height), 1, fptr_image) != 1)
        return 0;

    printf("Image width  : %u\n", width);
    printf("Image height : %u\n", height);

    return width * height * 3;
}

/* Open source image, secret file and output image */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        perror("Source image");
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        perror("Secret file");
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("Output image");
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;

        return e_failure;
    }

    return e_success;
}

/* Validate encoding command-line arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char *extn;

    // Validate source image
    extn = strrchr(argv[2], '.');

    if (extn != NULL && strcmp(extn, ".bmp") == 0)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Error: Source image must be a .bmp file.\n");
        return e_failure;
    }

    // Validate secret file and store its extension
    extn = strrchr(argv[3], '.');

    if (extn != NULL && extn != argv[3] && extn[1] != '\0')
    {
        if (strlen(extn) >= sizeof(encInfo->extn_secret_file))
        {
            printf("Error: Secret file extension is too long.\n");
            return e_failure;
        }

        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, extn);
    }
    else
    {
        printf("Error: Invalid secret file.\n");
        return e_failure;
    }

    // Validate output image name if provided
    if (argv[4] != NULL)
    {
        extn = strrchr(argv[4], '.');

        if (extn != NULL && strcmp(extn, ".bmp") == 0)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("Error: Output image must be a .bmp file.\n");
            return e_failure;
        }
    }
    else
    {
        // Use default output image name
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

/* Check whether the image has enough capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    long file_size;
    uint image_size;
    unsigned long long required_size;

    // Find the size of the secret file
    if (fseek(encInfo->fptr_secret, 0, SEEK_END) != 0)
        return e_failure;

    file_size = ftell(encInfo->fptr_secret);

    if (file_size < 0)
        return e_failure;

    encInfo->size_secret_file = file_size;
    rewind(encInfo->fptr_secret);

    // Get source image capacity
    image_size = get_image_size_for_bmp(encInfo->fptr_src_image);

    if (image_size == 0)
        return e_failure;

    // Calculate the number of bytes required to encode the data
    required_size = strlen(MAGIC_STRING)
                  + sizeof(int)
                  + strlen(encInfo->extn_secret_file)
                  + sizeof(int)
                  + (unsigned long long)encInfo->size_secret_file;

    if ((unsigned long long)image_size >= required_size * 8)
        return e_success;

    printf("Error: Image does not have enough capacity.\n");
    return e_failure;
}

/* Copy the BMP header into the output image */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];

    if (fread(arr, 1, 54, fptr_src_image) != 54)
        return e_failure;

    if (fwrite(arr, 1, 54, fptr_dest_image) != 54)
        return e_failure;

    return e_success;
}

/* Encode the magic string into the image */
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    return encode_string_to_image(
        magic_string, strlen(magic_string), encInfo);
}

/* Encode the size of the secret file extension */
Status encode_size_extn(EncodeInfo *encInfo)
{
    return encode_int_to_lsb(
        (int)strlen(encInfo->extn_secret_file),
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}

/* Encode an integer using the least significant bits */
Status encode_int_to_lsb(int data, FILE *fptr_src, FILE *fptr_stego)
{
    unsigned char arr[32];
    unsigned int value = (unsigned int)data;

    // Read 32 image bytes
    if (fread(arr, 1, 32, fptr_src) != 32)
        return e_failure;

    // Replace the least significant bit of each byte
    for (int i = 0; i < 32; i++)
    {
        char bit = (value >> i) & 1;

        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | bit;
    }

    // Write the modified bytes to the output image
    if (fwrite(arr, 1, 32, fptr_stego) != 32)
        return e_failure;

    return e_success;
}

/* Encode a string into the image */
Status encode_string_to_image(char *str, int size, EncodeInfo *encInfo)
{
    for (int i = 0; i < size; i++)
    {
        char arr[8];

        // Read 8 image bytes for one character
        if (fread(arr, 1, 8, encInfo->fptr_src_image) != 8)
            return e_failure;

        // Encode the character into the image bytes
        encode_byte_to_lsb(str[i], arr);

        if (fwrite(arr, 1, 8, encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

/* Encode one character into 8 image bytes */
Status encode_byte_to_lsb(char data, char *arr)
{
    for (int i = 0; i < 8; i++)
    {
        char bit = ((unsigned char)data >> i) & 1;

        arr[i] = arr[i] & (~1);
        arr[i] = arr[i] | bit;
    }
}

/* Encode the secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    return encode_string_to_image(
        (char *)file_extn,
        (int)strlen(file_extn),
        encInfo);
}

/* Encode the size of the secret file */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    return encode_int_to_lsb(
        (int)file_size,
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}

/* Encode the secret file contents */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char arr[8];

    rewind(encInfo->fptr_secret);

    // Read and encode each character from the secret file
    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        if (fread(arr, 1, 8, encInfo->fptr_src_image) != 8)
            return e_failure;

        encode_byte_to_lsb(ch, arr);

        if (fwrite(arr, 1, 8, encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    if (ferror(encInfo->fptr_secret))
        return e_failure;

    return e_success;
}

/* Copy the remaining image data without modification */
Status copy_remaining_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
            return e_failure;
    }

    if (ferror(fptr_src))
        return e_failure;

    return e_success;
}

/* Perform encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    // Step 1: Open the required files
    if (open_files(encInfo) == e_failure)
        return e_failure;

    printf(" Files opened successfully.\n");

    // Step 2: Check image capacity
    if (check_capacity(encInfo) == e_failure)
        goto failure;

    printf(" Image capacity checked successfully.\n");

    // Reset the source image pointer
    rewind(encInfo->fptr_src_image);

    // Step 3: Copy the BMP header
    if (copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
        goto failure;

    printf(" BMP header copied successfully.\n");

    // Step 4: Encode the magic string
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        goto failure;

    printf(" Magic string encoded successfully.\n");

    // Step 5: Encode the extension size
    if (encode_size_extn(encInfo) == e_failure)
        goto failure;

    printf(" Extension size encoded successfully.\n");

    // Step 6: Encode the secret file extension
    if (encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_failure)
        goto failure;

    printf("Secret file extension encoded successfully.\n");

    // Step 7: Encode the secret file size
    if (encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_failure)
        goto failure;

    printf("Secret file size encoded successfully.\n");

    // Step 8: Encode the secret file contents
    if (encode_secret_file_data(encInfo) == e_failure)
        goto failure;

    printf("Secret file data encoded successfully.\n");

    // Step 9: Copy the remaining image data
    if (copy_remaining_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
        goto failure;

    printf("Remaining image data copied successfully.\n");

    // Close all opened files
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    // Reset the file pointers after closing
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_stego_image = NULL;

    printf("SUCCESS: Encoding completed successfully.\n");
    return e_success;

failure:
    // Close the source image if it is open
    if (encInfo->fptr_src_image != NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
    }

    // Close the secret file if it is open
    if (encInfo->fptr_secret != NULL)
    {
        fclose(encInfo->fptr_secret);
        encInfo->fptr_secret = NULL;
    }

    // Close the output image if it is open
    if (encInfo->fptr_stego_image != NULL)
    {
        fclose(encInfo->fptr_stego_image);
        encInfo->fptr_stego_image = NULL;
    }

    printf("ERROR: Encoding failed.\n");
    return e_failure;
}