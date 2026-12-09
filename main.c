#include<stdio.h>
#include<string.h>

#include"mp3_tag.h"

int main(int argc,char *argv[])
{
    if(argc < 2)
    {
        printf("Invalid Argument!\n");
        return 0;
    }
    
    if(strcmp(argv[1],"--help") == 0)
    {
        if(argc != 2)
        {
            printf("Usage : ./a.out --help\n");
            return 0;
        }
        help();
    }
    else if(strcmp(argv[1],"-V") == 0)
    {
        if(argc != 3)
        {
            printf("Usage : ./a.out -V <mp3_file>\n");
            return 0;
        }
        view(argv[2]);
    }
    else if(strcmp(argv[1],"-e") == 0)
    {
        if(argc != 5)
        {
            printf("Usage : ./a.out -e <mp3_file> <-t/-a/-A/-y/-m/-c> <new_value>\n");
            return 0;
        }
        edit(argv[2],argv[3],argv[4]);
    }
    else
    {
        printf("Invalid Option!\n");
    }

    return 0;
    

}



/*
int main()
{
    int choice;
    do
    {
        printf("\n1. Help\n2. View\n3. Edit\n4. Exit\n\n");

        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                //help();
                break;

            case 2:
                view();
                break;

            case 3:
                //edit();
                break;

            case 4:
                printf("Exiting...!");
                break;

            default:
                printf("Please enter valid valid choice!");
        }
    } while (choice != 4);
    
}

*/