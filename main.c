
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

/* Check the operation type */
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])
{
    OperationType res;

    /* Check whether enough arguments are provided */
    if (argc < 2)
    {
        printf("ERROR: Insufficient arguments.\n");
        printf("Encoding: ./stego -e <source.bmp> <secret_file> [output.bmp]\n");
        printf("Decoding: ./stego -d <stego.bmp> [output_file]\n");
        return 1;
    }

    res = check_operation_type(argv);

    /* Encoding operation */
    if (res == e_encode)
    {
        EncodeInfo encinfo;

        if (argc < 4 || argc > 5)
        {
            printf("ERROR: Invalid encoding arguments.\n");
            printf("Usage: ./stego -e <source.bmp> <secret_file> [output.bmp]\n");
            return 1;
        }

        if (read_and_validate_encode_args(argv, &encinfo) == e_success)
        {
            if (do_encoding(&encinfo) == e_success)
            {
                printf("Encoding completed successfully.\n");
                return 0;
            }
            else
            {
                printf("ERROR: Encoding failed.\n");
                return 1;
            }
        }
        else
        {
            printf("ERROR: Invalid encoding arguments.\n");
            return 1;
        }
    }

    /* Decoding operation */
    else if (res == e_decode)
    {
        DecodeInfo decinfo;

        if (argc < 3 || argc > 4)
        {
            printf("ERROR: Invalid decoding arguments.\n");
            printf("Usage: ./stego -d <stego.bmp> [output_file]\n");
            return 1;
        }

        decinfo.stego_image_fname = argv[2];

        if (argc == 4)
        {
            decinfo.output_fname = argv[3];
        }
        else
        {
            decinfo.output_fname = "decoded_output";
        }

        decinfo.fptr_stego_image = NULL;
        decinfo.fptr_output = NULL;

        if (do_decoding(&decinfo) == e_success)
        {
            printf("Decoding completed successfully.\n");
            return 0;
        }
        else
        {
            printf("ERROR: Decoding failed.\n");
            return 1;
        }
    }

    /* Unsupported operation */
    else
    {
        printf("ERROR: Unsupported operation.\n");
        printf("Use -e for encoding or -d for decoding.\n");
        return 1;
    }
}