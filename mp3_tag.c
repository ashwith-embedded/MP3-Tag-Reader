#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"mp3_tag.h"

void hor_line(void);

void view(char *filename)
{
    FILE *fp;

    fp = fopen(filename,"rb");

    if(fp == NULL)
    {
        printf("Unable to open the file!");
        return;
    }

    char header[4];

    fread(header, 1, 3, fp);
    header[3] = '\0';

    if(strcmp(header,"ID3") == 0)
    {

        fseek(fp,10,SEEK_SET);

        hor_line();
        printf("\nMP3 Tag Reader And Editor for ID3v2\n");
        hor_line();
        printf("\n");


        for(int i = 0;i < 6;i++)
        {

            char frame_id[5];

            fread(frame_id, 1, 4,fp);
            frame_id[4] = '\0';

            unsigned int frame_size;

            fread(&frame_size, sizeof(frame_size), 1, fp);

            frame_size = convert_endian(frame_size);

            unsigned char flag[2];
            fread(flag, 1, 2, fp);

            char *frame_data;
            frame_data = malloc(frame_size + 1);

            if(frame_data == NULL)
            {
                printf("Memory allocation failed!\n");
                fclose(fp);
                return ;
            }

            fread(frame_data, 1, frame_size, fp);
            frame_data[frame_size] = '\0';

            if(strcmp(frame_id,"TIT2") == 0)
            {
                printf("Title : %s\n",frame_data + 1);
            }
            else if(strcmp(frame_id,"TPE1") == 0)
            {
                printf("Artist : %s\n",frame_data + 1);
            }
            else if(strcmp(frame_id,"TALB") == 0)
            {
                printf("Album : %s\n",frame_data + 1);
            }
            else if(strcmp(frame_id,"TYER") == 0)
            {
                printf("Year : %s\n",frame_data + 1);
            }
            else if(strcmp(frame_id,"TCON") == 0)
            {
                printf("Genre : %s\n",frame_data + 1);
            }
            else if(strcmp(frame_id,"COMM") == 0)
            {
                printf("Comment : %s\n",frame_data + 5);
            }

            free(frame_data);

        }

    }
    else
    {
        printf("ID3 Tag Not Found!\n");
    }
    hor_line();

    fclose(fp);

    return;
}

unsigned int convert_endian(unsigned int frame_size)
{
    unsigned int result = 0;

    result |= (frame_size & 0x000000FF) << 24;
    result |= (frame_size & 0x0000FF00) << 8;
    result |= (frame_size & 0x00FF0000) >> 8;
    result |= (frame_size & 0xFF000000) >> 24;

    return result;  
}

void hor_line(void)
{
    int i;
    for(i = 0;i < 70;i++)
    {
        printf("-");
    }

    return;
}

void help(void)
{
    printf("\n--------------------------------------------------\n");
    printf("       MP3 Tag Reader and Editor for ID3v2\n");
    printf("--------------------------------------------------\n\n");

    printf("-V <mp3_file>              : View MP3 file contents\n");

    printf("-e <mp3_file> -t <title>   : Edit song title\n");
    printf("-e <mp3_file> -a <artist>  : Edit artist name\n");
    printf("-e <mp3_file> -A <album>   : Edit album name\n");
    printf("-e <mp3_file> -y <year>    : Edit year\n");
    printf("-e <mp3_file> -g <genre>   : Edit genre\n");
    printf("-e <mp3_file> -c <comment> : Edit comment\n");

    printf("\n--------------------------------------------------\n");
}

void edit(char *filename, char *option, char *new_data)
{
    FILE *src;
    FILE *dest;

    src = fopen(filename,"rb");

    if(src == NULL)
    {
        printf("Unable to open source file!\n");
        return;
    }

    dest = fopen("dup.mp3","wb");

    if(dest == NULL)
    {
        printf("Unable to create duplicate file!\n");
        fclose(src);
        return;
    }
    printf("File opened successfully!\n");

    unsigned char header[10];

    fread(header, 1, 10, src);

    fwrite(header, 1, 10, dest);

    //printf("Header copied successfully!\n");

    for(int i = 0;i < 6;i++)
    {
        unsigned char frame_id[5];

        fread(frame_id, 1, 4, src);
        frame_id[4] = '\0';

        unsigned int frame_size;
        unsigned int original_frame_size;

        fread(&frame_size, sizeof(frame_size), 1, src);

        original_frame_size = frame_size;

        frame_size = convert_endian(frame_size);

        unsigned char flag[2];

        fread(flag, 1, 2, src);

        char *frame_data = malloc(frame_size);

        if(frame_data == NULL)
        {
            printf("Memory allocation failed!\n");
            fclose(src);
            fclose(dest);
            remove("dup.mp3");
            return;
        }

        fread(frame_data, 1, frame_size, src);

        int edit_frame = 0;
        int edit_comment = 0;

        if(strcmp(option,"-t") == 0 && strcmp(frame_id,"TIT2") == 0)
        {
            edit_frame = 1;
        }
        else if(strcmp(option,"-a") == 0 && strcmp(frame_id,"TPE1") == 0)
        {
            edit_frame = 1;
        }
        else if(strcmp(option,"-A") == 0 && strcmp(frame_id,"TALB") == 0)
        {
            edit_frame = 1;
        }
        else if(strcmp(option,"-y") == 0 && strcmp(frame_id,"TYER") == 0)
        {
            edit_frame = 1;
        }
        else if(strcmp(option,"-g") == 0 && strcmp(frame_id,"TCON") == 0)
        {
            edit_frame = 1;
        }
        else if(strcmp(option,"-c") == 0 && strcmp(frame_id,"COMM") == 0)
        {
            edit_comment = 1;
        }

        if(edit_frame)
        {
            char *new_frame_data;

            new_frame_data = malloc(strlen(new_data) + 1);

            if(new_frame_data == NULL)
            {
                printf("Memory allocation failed!\n");
                fclose(src);
                fclose(dest);
                remove("dup.mp3");
                return;
            }

            new_frame_data[0] = frame_data[0];

            strcpy(new_frame_data + 1, new_data);

            unsigned int original_new_frame_size;
            unsigned int new_frame_size = strlen(new_data) + 1;

            original_new_frame_size = new_frame_size;

            new_frame_size  = convert_endian(new_frame_size);

            fwrite(frame_id, 1, 4, dest);
            fwrite(&new_frame_size, sizeof(new_frame_size), 1, dest);
            fwrite(flag, 1, 2, dest);
            fwrite(new_frame_data, 1, original_new_frame_size, dest);

            free(new_frame_data);

        }
        else if(edit_comment)
        {
            char *new_frame_data;

            new_frame_data = malloc(strlen(new_data) + 5);

            if(new_frame_data == NULL)
            {
                printf("Memory allocation failed!\n");
                fclose(src);
                fclose(dest);
                remove("dup.mp3");
                return;
            }

            strncpy(new_frame_data,frame_data,5);

            strcpy(new_frame_data + 5, new_data);

            unsigned int original_new_frame_size;
            unsigned int new_frame_size = strlen(new_data) + 5;

            original_new_frame_size = new_frame_size;

            new_frame_size  = convert_endian(new_frame_size);

            fwrite(frame_id, 1, 4, dest);
            fwrite(&new_frame_size, sizeof(new_frame_size), 1, dest);
            fwrite(flag, 1, 2, dest);
            fwrite(new_frame_data, 1, original_new_frame_size, dest);

            free(new_frame_data);


        }

        else{
            fwrite(frame_id, 1, 4, dest);
            fwrite(&original_frame_size, sizeof(original_frame_size), 1, dest);
            fwrite(flag, 1, 2, dest);
            fwrite(frame_data, 1, frame_size, dest);
        }

         free(frame_data);
    }

    //copying remaining mp3 audio data
    int ch;
    
    while((ch = fgetc(src)) != EOF)
    {
        fputc(ch,dest);
    }


    fclose(src);
    fclose(dest);

    remove(filename);
    rename("dup.mp3",filename);

}