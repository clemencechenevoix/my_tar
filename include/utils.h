// ----- include ----- //
#include <stdio.h> // debuging

#include <fcntl.h> // include: open
#include <unistd.h> // include: close, lseek
#include <stdlib.h> // include: malloc, free

// ----- structure ----- //

typedef struct flags_s{
    char action;
    int* array_file;
    int length_file;
    int index_tarball;
    int status;
}flag_t;

typedef struct read_time_s{
    char** array_name;
    char** array_time;
    int length;
}read_time_t;

typedef struct posix_header
{                              /* byte offset */
  char name[100];               /*   0 */
  char mode[8];                 /* 100 */ //!
  char uid[8];                  /* 108 */ //! same
  char gid[8];                  /* 116 */ //! same
  char size[12];                /* 124 */ //! info pas bonne
  char mtime[12];               /* 136 */
  char chksum[8];               /* 148 */
  char typeflag[1];             /* 156 */
  char linkname[100];           /* 157 */
  char magic[6];                /* 257 */
  char version[2];              /* 263 */
  char uname[32];               /* 265 */
  char gname[32];               /* 297 */
  char devmajor[8];             /* 329 */
  char devminor[8];             /* 337 */
  char prefix[155];             /* 345 */
  char padding[12];             /* 500 */
                                /* 512 */
}start_header_t;

// ----- Function ----- //

int my_length(char*);
void my_strcpy(char*, char*);
void my_memset(void*, char, int);
void my_memset_int_array(int*, int, int);
int my_write(char*, int);
int my_power(int, int);
void my_itoa(char*, int, int);
int my_atoi(char*);

// - check - //
int check_if_char_in_string(char*, char);
int check_if_string_equal(char*, char*);
int check_if_file_exist(char*);

// - error - //
flag_t* error_flag(flag_t*, char*, int);

// - free - /
void free_flag(flag_t*);
void free_start_header(start_header_t*);
void free_file_time(read_time_t*, int);