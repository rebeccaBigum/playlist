#include "singly_linked_list.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TRACK_TITLE_SIZE 60

#define PLAYLIST_IN_PATH "playlist.txt"
#define PLAYLIST_OUT_PATH "playlist-out.txt"

//definerer fil pointer
FILE *f;

typedef char Data[TRACK_TITLE_SIZE];
Node *playlist;

char *remove_newline_if_exists(char *line) {
  //tjekker hvad længden er til \n symbol og hvis der ikke er der returnerer den længden til \0
  size_t len = strcspn(line, "\n");
  line[len] = '\0';
  return line; 

}

/// Reads lines from at `filename`, creates a node for each line and inserts nodes to `list`.
Node **load_file(const char *filename, Node **list) {
  // åbner filen til at kunne læse i
  f = fopen(filename, "r");

  //hvis der ikke er fil er der fejl
  if (!f) {
    perror(PLAYLIST_IN_PATH);
    exit(EXIT_FAILURE);
  }

  char line[TRACK_TITLE_SIZE];

  while (
      //læser en line fra f stream indtil der ikke er flere
      fgets(line, sizeof(line), f) 
  ) {
    //fjerner det ekstra eter
    remove_newline_if_exists(line);
    
    //laver ny node på en tom plads
    Node *new_node = (Node *)malloc(sizeof(Node));
    //sætter dens pointer til næste til at være null
    new_node->next = NULL;
    //laver plads til nyt array af char som indeholder sandtitlen
    Data *data = (Data *)malloc(sizeof(Data));
    //definerer newnodes sangtitel
    new_node->data = data;

    // Copy line to `new_node` and append `new_node` to `list`
    //giver data en værdi
    strncpy(*data, line, TRACK_TITLE_SIZE);
    //den sidste værdi skal være \0
    (*data)[TRACK_TITLE_SIZE - 1] = '\0';

    //hvis node listen er tom så sættes newnode som den første, ellers sættes tail->newnode
    if (*list == NULL) {
        *list = new_node;
    } else {
        tail(*list)->next = new_node;
    }
  }
  fclose(f);
  return list;
}

/// Saves `list` contents to the file at `filename`.
void save_file(const char *filename, Node *list) {
  // åbner fil i write tilstand
  f = fopen(filename, "w"); 

//peger på den node jeg er på
  Node *current = playlist;   

  // mens jeg er på en node printer jeg til filen og går så videre til næste
  while (current) {
        fprintf(f, "%s\n", (char *)current->data);
        current = current->next;
    }

  fclose(f);
  //// END SOLUTION
}

void print_tracks(const Node *const playlist) {
  //peget på starten af min linked list
  Node *current = (Node *)playlist;   
  //kører igennem mens jeg har noget i current og går så videre til næste 
  for (size_t i = 1; current; i++, current = current->next)
    printf("%2zu: %s\n", i, (char *)current->data);
}

int main() {
  //loader fil
  load_file(PLAYLIST_IN_PATH, &playlist);
  //printer fil i terminal
  print_tracks(playlist);

  // Deletion
  size_t node_index_to_del = 4;
  //sletter det på plads 4 og befrier den plads
  free(delete_at(&playlist, node_index_to_del));

  // inseter på plads 3
  Node node = {.data = "Tarkan – Şımarık 💋", .next = NULL};
  insert_at(&playlist, 3, &node);
//gemmer fil
  save_file(PLAYLIST_OUT_PATH, playlist);
}
