#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"


//read & validate encode args from argv
Status read_and_validate_encode_args(char*argv[],EncodeInfo*encInfo)
{
    //validate the bmp file
    if(strstr(argv[2],".bmp")!=NULL)
    {
        printf(".bmp found\n");
        encInfo->src_image_fname=argv[2];
    }
    else
    {
    printf(".bmp not present\n ");
    return e_failure;
    }

//validate the text file
    if(strstr(argv[3],".txt")!=NULL)
    {
        printf(".txt found\n");
        encInfo->secret_fname=argv[3];
    }
    else
    {
        printf(".txt not present\n ");
        return e_failure;
    }

//validate output image
    if(argv[4]!=NULL)
    {
        if(strstr(argv[4],".bmp")!=NULL)
        {
            printf("stego.bmp found\n");
            encInfo->stego_image_fname=argv[4];
        }
    }
    
    else
    {
        encInfo->stego_image_fname = "stego.bmp"; 
                
    }
        return e_success;
    
}

Status do_encoding(EncodeInfo *encInfo)
{

    printf("<------ Started Encoding ------>\n");

    if(open_files(encInfo) == e_success)
    {
        printf("All files opened successfully\n");
    }
    else
    {
        printf("Files not opened successfully\n");
        return e_failure;
    }

    printf("Enter magic string: ");
    scanf("%[^\n]", encInfo->magic);

    if(check_capacity(encInfo) == e_success)
    {
        printf("Check-capacity successful\n");
    }
    else
    {
        printf("Check-capacity is unsuccessful\n");
        return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("Header bytes copied successfully\n");
    }
    else
    {
        printf("Header bytes not copied\n");
        return e_failure;
    }

    if(encode_magic_string(encInfo->magic, encInfo) == e_success)
    {
        printf("Magic string encoded successfully\n");
    }
    else
    {
        printf("Failed to encode magic string\n");
        return e_failure;
    }

    if(encode_secret_file_extn_size(strlen(strchr(encInfo->secret_fname, '.')), encInfo) == e_success)
    {
        printf("Secret file extension size encoded successfully\n");
    }
    else
    {
        printf("Failed to encode secret file extension size\n");
        return e_failure;
    }

    if(encode_secret_file_extn(strchr(encInfo->secret_fname, '.'), encInfo) == e_success)
    {
        printf("Secret file extension encoded successfully\n");
    }
    else
    {
        printf("Failed to encode secret file extension\n");
        return e_failure;
    }

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
    {
        printf("Secret file size encoded successfully\n");
    }
    else
    {
        printf("Failed to encode secret file size\n");
        return e_failure;
    }

    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf("Secret file data encoded successfully\n");
    }
    else
    {
        printf("Failed to encode secret file data\n");
        return e_failure;
    }

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("Remaining image data copied successfully\n");
    }
    else
    {
        printf("Failed to copy remaining image data\n");
        return e_failure;
    }

    return e_success;

}  

Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");;
    
    if(encInfo->fptr_src_image == NULL)
    {
        printf("Source file is not present\n");
        return e_failure;
    }
    
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if(encInfo->fptr_secret == NULL)
    {
        printf("Secret file is not present\n");
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if(encInfo->image_capacity > strlen(encInfo->magic) * 8 + 32 + 32 + 32 + encInfo->size_secret_file * 8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    int wid, len;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&wid, 4, 1, fptr_image);
    fread(&len, 4, 1, fptr_image);

    return len * wid * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);

    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);

    char buffer[54];

    fread(buffer, 54, 1, fptr_src_image);
    fwrite(buffer, 54, 1, fptr_dest_image);
    
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // Pass the string, its length, and the encInfo pointer matching the 3-argument signature
    return encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo);
}


Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    char image_buffer[8]; // Array to hold 8 bytes of image data for 1 byte of secret data
    for (int i = 0; i < size; i++)
    {
        // Read 8 bytes from source image
        if (fread(image_buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        // Encode 1 byte into the LSB of those 8 image bytes
        encode_byte_to_lsb(data[i], image_buffer);

        // Write the modified 8 bytes into stego image
        if (fwrite(image_buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }
    return e_success;
}


Status encode_byte_to_lsb(char data, char *buffer)
{
    for(int i = 0; i < 8; i++)
    {
        buffer[i] = (buffer[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }

    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    return encode_int_to_image(size, encInfo);
}

Status encode_int_to_image(int size, EncodeInfo *encInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, encInfo->fptr_src_image);

    for(int i = 31; i >= 0; i--)
    {
        buffer[31 - i] = (((size & (1 << i)) >> i)  |  (buffer[31 - i] & 0xFE));
    }

    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}


Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
return encode_data_to_image((char *)file_extn, strlen(file_extn), encInfo);
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    return encode_int_to_image(file_size, encInfo);
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char buffer[8];

    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        char ch = fgetc(encInfo->fptr_secret);
        encode_byte_to_lsb(ch, buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;

    while(fread(&buffer, 1, 1, fptr_src) == 1)
    {
        fwrite(&buffer, 1, 1, fptr_dest);
    }

    return e_success;
}