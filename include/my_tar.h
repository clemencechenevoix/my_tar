// ----- include ----- //
#include <sys/stat.h> // include: stat, lstat
#include <dirent.h> // opendir, closedir
#include <sys/sysmacros.h> // major, minor

#include "./utils.h"

// ----- function ----- //

// --- option.c --- //

int create_file(char*);
int add_tar_content(char*, char*, int, int);

// - main_var (flags) - //
flag_t* get_main_var(char**, int);

// - create - /
int create_tarball(flag_t*, char**);

// - print - //
int print_tarball(flag_t*, char**);

// - update - //
int update_tarball(flag_t*, char**);

// - update time - //
int update_time_tarball(flag_t*, char**);

// --- my_tar.c --- //
void my_tar(flag_t*, char**);