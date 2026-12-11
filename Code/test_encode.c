#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

int main(int argc, char **argv)
{
    int ret = check_operation_type(argv , argc);
    
    if(ret == e_encode)
    {
        printf("We choosed encoding\n");

        EncodeInfo *encInfo;
        if(read_and_validate_encode_args(argv ,argc, encInfo) == e_success)
        {
            printf("Read and validate successfull\n");
        }
        else
        {
            printf("Read and vaildate unsucessfull\n");
        }
    }
    else if(ret == e_decode)
    {
        printf("We choose decoding\n");
        
    }
    else
    {
        printf("Invalid Input Arguments , Enter correct arrguments\n\n");
        return e_failure;
    }

    return e_success;
}

OperationType check_operation_type(char *argv[] , int argc)
{
    if(argc > 1)
    {
        if(strcmp(argv[1],"-e") == 0)
        {
            return e_encode;
        }
        else if(strcmp(argv[1],"-d") == 0)
        {
            return e_decode;
        }
        else
        {
            return e_unsupported;
        }
    }
    else
    {
        return e_unsupported;
    }
}

