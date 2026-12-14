// ----- include ----- //
#include "../include/my_tar.h"

// ----- function ----- //

void my_tar(flag_t* struct_flag, char** argv) {
    if (struct_flag->action == 'c') {
        create_tarball(struct_flag, argv);
    } else if (struct_flag->action == 't') {
        print_tarball(struct_flag, argv);
    } else if (struct_flag->action == 'r') {
        update_tarball(struct_flag, argv);
    } else if (struct_flag->action == 'u') {
        update_time_tarball(struct_flag, argv);
    }
}