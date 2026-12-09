#ifndef MP3TAG_H
#define MP3TAG_H

void help(void);
void view(char *filename);
void edit(char *filename, char *option, char *new_data);

unsigned int convert_endian(unsigned int);

#endif
