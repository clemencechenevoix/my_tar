// ----- include ----- //
#include "../include/my_tar.h"

// ----- main ----- //

int main(int argc, char** argv) {
    flag_t* struct_flag = get_main_var(argv, argc);
    if (struct_flag->status < 0) {
        free_flag(struct_flag);
        return 0;
    }

    print_tarball(struct_flag, argv);

    if (struct_flag->status < 0) {
        printf("my_tar: Exiting with failure status due to previous errors\n");
    }

    free_flag(struct_flag);

    return 0;
}

// récupéré les Flags() (juste après -t tarball, flag de type avant un fichier si -t après fichier juste à ajouter)
//     gestion erreur Flags
//     appelle bonne fonction()
//     gestion erreur fonction
//     free struct et var