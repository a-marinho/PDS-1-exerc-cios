#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct user{
    char *name;
    int idade;
    struct address *addr;
};

struct address {
    char *line;
    int number;
    int zipcode;
};

struct user *create_user(const char *input) {
    struct user *user= malloc(sizeof(struct user));
    
    if(user==NULL) {
        return NULL;
    }
    
    char copia[strlen(input)+1];
    strcpy(copia,input); 
    
    char *nome=strtok(copia,"#");
    if(nome==NULL) {
        free(user);
        return NULL;
    }
    user->name = malloc((strlen(nome) +1) * sizeof(char));
    if(user->name == NULL) {
        free(user);
        return NULL;
    }
    strcpy(user->name,nome);
    
    char *idade=strtok(NULL,"#");
    if(idade==NULL) {
        free(user->name);
        free(user);
        return NULL;
    }
    user->idade=atoi(idade);
    
    user->addr = malloc(sizeof(struct address));
    if(user->addr == NULL) {
        free(user->name);
        free(user);
        return NULL;
    }
    
    char *rua = strtok(NULL,"|");
    if(rua==NULL) {
        free(user->addr);
        free(user->name);
        free(user);
        return NULL;
    }
    user->addr->line = malloc((strlen(rua)+1) * sizeof(char));
    if(user->addr->line == NULL) {
        free(user->addr);
        free(user->name);
        free(user);
        return NULL;
    }
    strcpy(user->addr->line, rua);
    
    char *numero=strtok(NULL,"|");
    char *cep=strtok(NULL,"|");
    
    if(numero==NULL || cep==NULL) {
        free(user->addr->line);
        free(user->addr);
        free(user->name);
        free(user);
        return NULL;
    }
    user->addr->number = atoi(numero);
    user->addr->zipcode=atoi(cep);
    
    return user;
}

void free_user(struct user *user) {
    free(user->addr->line);
    free(user->addr);
    free(user->name);
    free(user);
}

struct user **create_user_database(int n) {
    struct user **lista= malloc(n * sizeof(struct user*));
    if(*lista == NULL) {
        return NULL;
    }

    int i;
    for(i=0;i<n;i++) {
        lista[i] = malloc(sizeof(struct user));
        if(lista==NULL) {
            free(*lista);
            return NULL;
        }
        char input[256];
        fgets(input,sizeof(input),stdin);

        lista[i] = create_user(input);
    }
}

void free_user_database(struct user **db, int n) {
    int i;
    for(i=0;i<n;i++) {
        free_user(db[i]);
    }
    free(db); 
}