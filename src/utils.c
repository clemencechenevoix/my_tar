// ----- include ----- //
#include "../include/utils.h"

// ----- function ----- //

/** 
* @brief count the number of characters in a string
* @param char* str (a word or a sentence)
* @return int (the length of the string)
*/
int my_length(char* string) {
    int index = 0;
    while (string[index] != '\0') {
        index += 1;
    }
    return index;
}

int my_power(int number, int power) {
    if(power == 0) {
        return 1;
    }

    int index = 1;
    int result = number;
    while(index < power) {
        result = result * number;
        index += 1;
    }
    return result;
}

/** 
* @brief copy string_copy into string_var
* @param char* string_var (a malloc buffer with enough place)
* @param char* string_copy (the string to copy)
* @return void
*/
void my_strcpy(char* string_var, char* string_copy) {
    int index = 0;
    int length = my_length(string_copy);
    while (index < length) {
        string_var[index] = string_copy[index];
        index += 1;
    }
    string_var[index] = '\0';
    return;
}

/** 
* @brief replace all character of the given string by a given character
* @param char* string
* @param char charact
* @param int length (the length of the string)
* @return void
*/
void my_memset(void* string, char charact, int length) {
    int index = 0;
    unsigned char* pointer = string;

    while (index < length) {
        *pointer = charact;
        pointer += 1;
        index += 1;
    }
}

void my_memset_int_array(int* int_array, int length, int integer) {
    int index = 0;
    
    while (index < length) {
        int_array[index] = integer;
        index += 1;
    }
}

int my_write(char* string, int fd) {
    return write(fd, string, my_length(string));
}

void my_itoa(char* buffer, int number, int type) {
    int index_buffer = 0;
    int dividend = number;

    while (dividend > 0) {
        dividend = dividend / type;
        index_buffer += 1;
    }

    dividend = number;
    buffer[index_buffer] = '\0';
    index_buffer -= 1;
    while (dividend > 0) {
        buffer[index_buffer] = 48 + (dividend % type);
        dividend = dividend / type;
        index_buffer -= 1;
    }
};

int my_atoi(char* string) {
    return 0;
};

// - check - //

/** 
* @brief search if the given character is in the given string
* @param char* string
* @param char charact
* @return int 1 if found, else 0
*/
int check_if_char_in_string(char* string, char charact) {
    int index = 0;
    while (index < my_length(string)) {
        if (string[index] == charact) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

/** 
* @brief compare two string and return if they're the same
* @param char* string1 (a malloc buffer with enough place)
* @param char* string2 (the string to copy)
* @return 1 if the same, 0 if not
*/
int check_if_string_equal(char* string1, char* string2) {
    int index = 0;
    int length = my_length(string1);

    if (length != my_length(string2)){
        return 0;
    }

    while (index < length) {
        if (string1[index] != string2[index]){
            return 0;
        }
        index += 1;
    }
    return 1;
}

int check_if_file_exist(char* file_name) {
    int fichier = open(file_name, O_RDONLY);
    if(fichier != -1) {
        close(fichier);
        return 1;
    } else {
        return 0;
    }
}

// - eror - //
flag_t* error_flag(flag_t* struct_flag, char* error_message, int status){
    printf("%s", error_message);
    struct_flag->status = status;
    return struct_flag;
}

// - free - //

void free_flag(flag_t* struct_flag) {
    if(struct_flag->status != -1) {
        free(struct_flag->array_file);
    }
    free(struct_flag);
}

void free_start_header(start_header_t* struct_start_header) {
    free(struct_start_header);
}

void free_file_time(read_time_t* file_time, int status) {
    int index = 0;

    if (status >= 0) {
        while (index < file_time->length) {
            free(file_time->array_name[index]);
            free(file_time->array_time[index]);
            index += 1;
        }
    }

    free(file_time->array_name);
    free(file_time->array_time);
    free(file_time);
}