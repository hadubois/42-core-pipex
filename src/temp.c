#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

// Fonction pour trouver le chemin d'un binaire
char *find_binary(const char *binary_name, char *env[]) {
    // Récupérer la variable PATH dans env
    char *path_env = NULL;
    for (int i = 0; env[i]; i++) {
        if (strncmp(env[i], "PATH=", 5) == 0) {
            path_env = env[i] + 5; // Sauter "PATH="
            break;
        }
    }

    if (!path_env) return NULL; // Si PATH n'est pas défini

    // Parcourir chaque dossier dans PATH
    char *token = strtok(path_env, ":");
    while (token) {
        char full_path[512];
        snprintf(full_path, sizeof(full_path), "%s/%s", token, binary_name);

        // Vérifier si le fichier existe et est exécutable
        if (access(full_path, X_OK) == 0) {
            return strdup(full_path); // Retourner le chemin du binaire trouvé
        }

        token = strtok(NULL, ":");
    }

    return NULL; // Aucun binaire trouvé
}

int main(int argc, char *argv[], char *env[]) {
    // Vérifier si un binaire est passé en argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <nom_du_binaire>\n", argv[0]);
        return 1;
    }

    // Chercher le chemin du binaire
    char *binary = find_binary(argv[1], env);
    if (binary) {
        printf("Chemin trouvé : %s\n", binary);
        free(binary);
    } else {
        printf("Binaire non trouvé.\n");
    }

    return 0;
}

