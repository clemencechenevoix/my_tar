// ----- include ----- //
#include "../include/my_tar.h"

// ----- function ----- //

// - create file - //

int create_file(char* file_name) {
    int file = open(file_name, O_CREAT);
    if (file != -1) {
        close(file);
    }
    return 0;
}

// - add content - //

void set_mode_string(char* mode, char* string) {
    int index = 0;

    while (index < 3) {
        mode[index] = string[index + 3];
        index += 1;
    }
    mode[index] = '\0';
}

void set_typeflag(start_header_t* struct_start_header) {
    char* mode = malloc(sizeof(char) * 4);
    set_mode_string(mode, struct_start_header->mode);

    DIR* directory;
    directory = opendir(struct_start_header->name);
    if(directory != NULL) {
        struct_start_header->typeflag[0] = '5';
        closedir(directory);
    } else {
        struct_start_header->typeflag[0] = '0';
    }

    my_memset(struct_start_header->mode, '0', my_length(struct_start_header->mode));
    my_strcpy(struct_start_header->mode, mode);
    free(mode);
}

void set_number_format(char* number_string, int size_length) {
    int length = my_length(number_string);
    int index = 0;
    if (length >= size_length - 1) {
        return;
    }

    char temp[size_length];
    my_strcpy(temp, number_string);
    
    my_memset(number_string, '0', size_length - 1);
    while (index < length) {
        number_string[size_length - 1 - length + index] = temp[index];
        index += 1;
    }
}

void set_number(start_header_t* struct_start_header) {
    set_number_format(struct_start_header->mode, sizeof(struct_start_header->mode));
    set_number_format(struct_start_header->uid, sizeof(struct_start_header->uid));
    set_number_format(struct_start_header->gid, sizeof(struct_start_header->gid));
    set_number_format(struct_start_header->size, sizeof(struct_start_header->size));
    set_number_format(struct_start_header->mtime, sizeof(struct_start_header->mtime));
}

int get_chksum(void* struct_start_header) {
    int count = 0;
    int index;
    unsigned char* pointer = struct_start_header;

    while (index < 512) {
        count += *pointer ;
        pointer += 1;
        index += 1;
    }

    return count;
}

void set_chksum(start_header_t* struct_start_header) {
    my_memset(struct_start_header->chksum, ' ', sizeof(struct_start_header->chksum));
    my_itoa(struct_start_header->chksum, get_chksum(struct_start_header), 8);
    struct_start_header->chksum[sizeof(struct_start_header->chksum) - 2] = 0;
    set_number_format(struct_start_header->chksum, sizeof(struct_start_header->chksum) - 1);
    
}

start_header_t* create_start_header(char* file_name) {
    start_header_t* struct_start_header = malloc(sizeof(start_header_t));
    my_memset(struct_start_header, 0, 512);
    
    struct stat informations;
    stat(file_name, &informations);
    // vérifié stat
    
    my_strcpy(struct_start_header->name,file_name);
    
    // stat
    my_itoa(struct_start_header->mode, informations.st_mode, 8);
    my_itoa(struct_start_header->uid, informations.st_uid, 8);
    my_itoa(struct_start_header->gid, informations.st_gid, 8);
    my_itoa(struct_start_header->size, informations.st_size, 8);
    my_itoa(struct_start_header->mtime, informations.st_mtime, 8);
    my_itoa(struct_start_header->devmajor, major(informations.st_dev), 10);
    my_itoa(struct_start_header->devminor, minor(informations.st_dev), 10);

    // struct_start_header->linkname
    my_strcpy(struct_start_header->magic, "ustar");
    my_strcpy(struct_start_header->version, "00");
    // struct_start_header->uname
    // struct_start_header->gname
    // struct_start_header->prefix
    
    set_typeflag(struct_start_header);
    set_number(struct_start_header);
    set_chksum(struct_start_header);
    
    return struct_start_header;
}

void write_file_content(char* file_name, char* null_string, int fd) {
    char read_buffer[512];

    int file_to_read = open(file_name, O_RDWR);
    int nb = 512;

    while(nb == 512) {
        nb = read(file_to_read, read_buffer, 512);
        write(fd, read_buffer, nb);
    }
    close(file_to_read);
    write(fd, null_string, 512 - nb);
}

int add_tar_content(char* file_name, char* null_string, int fd, int is_folder) { // caracter null = 0
    start_header_t* struct_start_header = create_start_header(file_name);
    write(fd, struct_start_header, 512);
    free_start_header(struct_start_header);
    if (is_folder == 0) {
        write_file_content(file_name, null_string, fd);
    }    

    return 0;
}

// --- main var (flags) --- //

int check_argv_1(flag_t* struct_flag, char** argv) {
    int length = my_length(argv[1]);
    if (argv[1][0] =! "-" || length < 2 || length > 3) {
        error_flag(struct_flag, "my_tar: You must specify one and only one of the '-ctrux' options\n", -1);
        return -1;
    }

    char* autorize_action = malloc(sizeof(char) * 6);
    my_strcpy(autorize_action, "ctrux");

    int is_f = 0;
    int index = 2;

    if (check_if_char_in_string(autorize_action, argv[1][1]) == 0) {
        free(autorize_action);
        error_flag(struct_flag, "my_tar: You must specify one and only one of the '-ctrux' options\n", -1);
        return -1;
    }
    struct_flag->action = argv[1][1];

    if (length == 3) {
        if(argv[1][2] != 'f') {
            free(autorize_action);
            error_flag(struct_flag, "my_tar: You must specify one and only one of the '-ctrux' options\n", -1);
            return -1;
        } else {
            is_f = 1;
            struct_flag->index_tarball = 2;
            index += 1;
        }
    }
    free(autorize_action);
    return is_f;
}

int check_argv(flag_t* struct_flag, char** argv, int argc, int is_f, int index) {
    int nb_file = 0;

    while (index < argc) {
        if (argv[index][0] == '-') {
            if ((is_f == 0) || (my_length(argv[index]) == 2 && argv[index][1] == 'f')) {
                if(index + 1 >= argc) {
                    error_flag(struct_flag, "my_tar: You may indicate an archive with -f\n", -3);
                    return -1;
                }else {
                    index += 1;
                    struct_flag->index_tarball = index;
                    is_f = 1;
                }
            } else {
                error_flag(struct_flag, "my_tar: You may not specify more than one '-ctrux' or '-f' option\n", -2);
                return -1;
            }
        } else {
            if (struct_flag->action == 't' || struct_flag->action == 'x' || check_if_file_exist(argv[index]) == 1){
                struct_flag->array_file[nb_file] = index;
                nb_file += 1;
            } else {
                printf("my_tar: %s", argv[index]);
                error_flag(struct_flag, ": can't open file or directory\n", -4);
                return -1;
            }
        }
        index += 1;
    }
    struct_flag->length_file = nb_file;
    return is_f;
}

flag_t* get_main_var(char** argv, int argc) {
    flag_t* struct_flag = malloc(sizeof(flag_t));
    struct_flag->status = 0;

    if(argc < 3) {
        return error_flag(struct_flag, "my_tar: You must specify one of the '-ctrux' options\n", -1);
    }
    
    int is_f = check_argv_1(struct_flag, argv);
    if (struct_flag->status < 0) {
        return struct_flag;
    }

    struct_flag->array_file = malloc(sizeof(int) * (argc - 2));

    int index = 2;
    if (is_f == 1) {
        index += 1;
    }

    is_f = check_argv(struct_flag, argv, argc, is_f, index);
    if (struct_flag->status < 0) {
        return struct_flag;
    }
    
    if (is_f == 0) {
        return error_flag(struct_flag, "my_tar: Refusing to write archive contents to terminal (missing -f option?)\n", -5);
    }

    return struct_flag;
}


// --- create tarball --- //

// - folder gestion - //

/**
* @brief find the path of the file with the named file_name
* @param char* file_name (the name of the file)
* @param char* folder_name (the name of the folder containing the file)
* @return char* the path of the file
*/
char* get_path(char* folder_name, char* file_name){
    int length_folder_name = my_length(folder_name);
    int length_file_name = my_length(file_name);
    char* path = malloc(sizeof(char) * ( length_folder_name + length_file_name + 2));
    int index = 0;
    int index_path = 0;
    
    while (index < length_folder_name) {
        path[index_path] = folder_name[index];
        index += 1;
        index_path += 1;
    }

    if (folder_name[length_folder_name - 1] != '/'){
        path[index_path] = '/';
        index_path += 1;
    }    
    
    index = 0;
    while (index < length_file_name) {
        path[index_path] = file_name[index];
        index += 1;
        index_path += 1;
    }
    path[index_path] = '\0';
    return path;
}

int get_folder_info(char* folder_name, char* null_string, int fd) {
    printf("b\n");
    DIR* directory;
    DIR* entry_directory;
    struct dirent* entry;
    char* path;
    
    directory = opendir(folder_name);
    if(directory == NULL){
        printf("Error openning directory\n");
        return 0;
    }

    entry = readdir(directory);
    entry = readdir(directory);
    while((entry = readdir(directory)) != NULL) {
        path = get_path(folder_name, entry->d_name);

        entry_directory = opendir(path);
        if(entry_directory != NULL){
            printf("c\n");
            closedir(entry_directory);
            add_tar_content(path, null_string, fd, 1);
            get_folder_info(path, null_string, fd);
        } else {
            printf("d\n");
            add_tar_content(path, null_string, fd, 0);
        }

        free(path);
    }

    if(closedir(directory) == -1){
        printf("Error closing directory\n");
        return -2;
    }
    return 0;
}

// - create - //

int create_tarball(flag_t* struct_flag, char** argv) {
    if(struct_flag->length_file == 0){
        printf("my_tar: Cowardly refusing to create an empty archive\n");
        return -1;
    }

    char null_string[512] = {0};

    int status = 0;

    DIR* directory;
    directory = opendir(argv[struct_flag->index_tarball]);
    if(directory != NULL){
        printf("my_tar: %s: Cannot open: Is a directory\n", argv[struct_flag->index_tarball]);
        closedir(directory);
        return -2;
    }
    if(check_if_file_exist(argv[struct_flag->index_tarball]) == 0){
        status = create_file(argv[struct_flag->index_tarball]); // pas oublier ajouté dernière ligne qui correspond à ?

        if(status < 0) {
            printf("my_tar: the program encountered an error\n");
            return status;
        }
    }

    int index = 0;
    int file = open(argv[struct_flag->index_tarball], O_WRONLY);
    while(index < struct_flag->length_file) {
        directory = opendir(argv[struct_flag->array_file[index]]);

        if(directory != NULL){
            closedir(directory);
            status = add_tar_content(argv[struct_flag->array_file[index]], null_string, file, 1);
            get_folder_info(argv[struct_flag->array_file[index]], null_string, file);
        } else {
            status = add_tar_content(argv[struct_flag->array_file[index]], null_string, file, 0);
        }

        if(status < 0) {
            printf("my_tar: the program encountered an error\n");
            close(file);
            return status;
        }
        index += 1;
    }

    write(file, null_string, 512);
    write(file, null_string, 512);
    close(file);
    return status;
}

// --- print tarball --- //

int print_all_tarball(int fd) {
    char read_buffer[512];
    int nb = 512;
    int is_header = 1;

    nb = read(fd, read_buffer, 512);
    while(nb == 512) {
        if (is_header == 1) {
            write(0, read_buffer, 100);
            write(0, "\n", 1);
            
            if (read_buffer[156] != '5') {
                is_header = 0;
            }
        } else if (read_buffer[511] == 0) {
            is_header = 1;
        }
        
        nb = read(fd, read_buffer, 512);
    }
    
    return 0;
}

int check_if_name_equal(char* string, char* read_buffer, char is_folder) {
    int index = 0;
    int length = my_length(string);

    if (is_folder != 1 && length != 100 && read_buffer[length] != 0){
        return 0;
    }

    while (index < length) {
        if (string[index] != read_buffer[index]){
            return 0;
        }
        index += 1;
    }

    return 1;
}

void check_printing_file(flag_t* struct_flag, char** argv, char* read_buffer, int* is_found, int fd) {
    int index = 0;
    int found = 0;
    int is_folder = 0;
    
    DIR* directory;

    while (index < struct_flag->length_file && found == 0) {
        directory = opendir(argv[struct_flag->array_file[index]]);
        if (directory != NULL) {
            is_folder = 1;
            closedir(directory);
        }
        if (check_if_name_equal(argv[struct_flag->array_file[index]], read_buffer, is_folder) == 1) {
            write(0, read_buffer, 100);
            write(0, "\n", 1);
            found = 1;
        } else {
            index += 1;
        }
        
        is_folder = 0;
    }

    if (index < struct_flag->length_file && found == 1) {
        is_found[index] = 1;
    }
}

int print_part_tarball(flag_t* struct_flag, char** argv, int fd) {
    char read_buffer[512];
    int nb = 512;
    int is_header = 1;

    int* is_found = malloc(sizeof(int) * struct_flag->length_file);
    my_memset_int_array(is_found, struct_flag->length_file, 0);

    nb = read(fd, read_buffer, 512);
    while(nb == 512) {
        if (is_header == 1) {
            check_printing_file(struct_flag, argv, read_buffer, is_found, fd);
            
            if (read_buffer[156] != '5') {
                is_header = 0;
            }
        } else if (read_buffer[511] == 0) {
            is_header = 1;
        }
        
        nb = read(fd, read_buffer, 512);
    }

    int index = 0;
    while (index < struct_flag->length_file) {
        if (is_found[index] == 0) {
            printf("my_tar: %s: Not found in archive\n", argv[struct_flag->array_file[index]]);
            struct_flag->status = -6;
        }
        index += 1;
    }

    free(is_found);
    return 0;
}

int print_tarball(flag_t* struct_flag, char** argv) {
    int file = open(argv[struct_flag->index_tarball], O_RDONLY);

    if (struct_flag->length_file == 0) {
        print_all_tarball(file);
    } else {
        print_part_tarball(struct_flag, argv, file);
    }

    close(file);
    return 0;
}

// --- update tarball --- //

int update_tarball(flag_t* struct_flag, char** argv) {
    if (struct_flag == 0) {
        return 0;
    }

    int file = open(argv[struct_flag->index_tarball], O_RDWR);
    char null_string[512] = {0};
    int index = 0;
    int status = 0;
    DIR* directory;

    lseek(file, -1024, SEEK_END);
  
    while(index < struct_flag->length_file) {
        directory = opendir(argv[struct_flag->array_file[index]]);

        if(directory != NULL){
            closedir(directory);
            status = add_tar_content(argv[struct_flag->array_file[index]], null_string, file, 1);
            get_folder_info(argv[struct_flag->array_file[index]], null_string, file);
        } else {
            status = add_tar_content(argv[struct_flag->array_file[index]], null_string, file, 0);
        }

        if(status < 0) {
            printf("my_tar: the program encountered an error\n");
            close(file);
            return status;
        }
        index += 1;
    }
    write(file, null_string, 512);
    write(file, null_string, 512);
    close(file);
    return status;
}

// --- update tarball if newer --- //

int get_nb_elm_tarball(char* read_buffer, int fd) {
    int counter = 0;
    int is_header = 1;
    int nb_read = read(fd, read_buffer, 512);

    while(nb_read == 512) {
        if (is_header == 1) {
            counter += 1;

            if (read_buffer[156] != '5') {
                is_header = 0;
            }
        } else if (read_buffer[511] == 0) {
            is_header = 1;
        }
        
        nb_read = read(fd, read_buffer, 512);
    }

    return counter;
}

void get_time(read_time_t* file_time, char* read_buffer, int index_array) {
    int index_character = 0;
    
    file_time->array_time[index_array] = malloc(sizeof(char) * 12);
    while (index_character < 12) {
        file_time->array_time[index_array][index_character] = read_buffer[136 + index_character];
        index_character += 1;
    }
}

read_time_t* read_update_tarball(flag_t* struct_flag, char** argv, int fd) {
    char read_buffer[512];
    int is_header = 1;
    int index = 0;
    int nb_file = get_nb_elm_tarball(read_buffer, fd);
    printf("nb_file: %d\n", nb_file);

    read_time_t* file_time = malloc(sizeof(read_time_t));
    file_time->array_name =  malloc(sizeof(char*) * nb_file);
    file_time->array_time = malloc(sizeof(char*) * nb_file);
    file_time->length = nb_file;

    lseek(fd, 0, SEEK_SET);
    int nb_read = read(fd, read_buffer, 512);
    if(nb_read != 512){
        error_flag(struct_flag, "my_tar: Does not look like a tarball\n", -9);
    }
    printf("0\n");
    while(nb_read == 512 && index < nb_file) {
        printf("a\n");
        if (is_header == 1) {
            file_time->array_name[index] = malloc(sizeof(char) * (my_length(read_buffer) + 1));
            printf("b\n");
            my_strcpy(file_time->array_name[index], read_buffer);
            printf("c\n");
            get_time(file_time, read_buffer, index);
            index += 1;

            if (read_buffer[156] != '5') {
                is_header = 0;
            }
        } else if (read_buffer[511] == 0) {
            is_header = 1;
        }
        
        nb_read = read(fd, read_buffer, 512);
    }

    return file_time;
}

int update_time_tarball(flag_t* struct_flag, char** argv) {
    if (struct_flag == 0) {
        return 0;
    }

    int file = open(argv[struct_flag->index_tarball], O_RDWR);
    char null_string[512] = {0};
    int index = 0;
    int status = 0;
    DIR* directory;

    read_time_t* file_time = read_update_tarball(struct_flag, argv, file);
    if (struct_flag->status < 0) {
        close(file);
        free_file_time(file_time, struct_flag->status);
        return struct_flag->status;
    }

    lseek(file, -1024, SEEK_END);

    while (index < file_time->length) {
        printf("%s\n",file_time->array_name[index]);
        write(0, file_time->array_time[index], 12);
        write(0, "\n", 1);
        index += 1;
    }

    // write(file, null_string, 512);
    // write(file, null_string, 512);
    close(file);
    free_file_time(file_time, struct_flag->status);
    return status;
}