#include "singly_linked_list.h"
#include <stddef.h>
#include <stdlib.h>
//funktion til at finde noden jeg før det nummer node jeg indsætter
static Node *prev_node_at(Node *head, size_t n) {
   Node *current = head;
   Node *prev = NULL;

  if (current) {
    size_t i = 0;
    while (i != n && current) {
      prev = current;
      current = current->next;
      ++i;
    }
    if (i != n)
      return NULL;
    else
      return prev;
  }
  return prev;
}

//indsætter ny node på n'te plads
Node *insert_at(Node **head, size_t n, Node *node) {
  if (!n) {
    node->next = *head;
    *head = node;
    return node;
  }
  //finder noden lige før
  Node *prev_node = prev_node_at(*head, n);
  //sætter noden før til den nye og den nye til pege på det den før pegede på
  Node *next_node = prev_node->next;
  prev_node->next = node;
  node->next = next_node;
  return node;
}

//returnerer mængden af noder i listen
size_t list_len(Node *head) {
  Node *current = head;

  if (current) {
    size_t len = 1;
    while ((current = current->next)) {
      ++len;
    }
    return len;
  }
  return 0;
}

//returnerer en pointer til den n'te node i listen
Node *node_at(Node *head, size_t n) {
  Node *current = head;

  for (size_t i = 0; i < n;) {
    if (current) {
      current = current->next;
      ++i;
    } else
      return NULL;
  }
  return current;
}
// Node *node_idx(Node *head, size_t n);
//sletter noden på position n
void *delete_at(Node **head, size_t n) {
  size_t len = list_len(*head);
  if (n >= len || *head == NULL) {
    // Out of bounds or empty list
    return NULL;
  }
  Node *current = *head;
  if (n == 0) {
    *head = current->next;
    void *data = current->data;
    free(current);
    return data;
  } else {
    Node *prev = prev_node_at(*head, n);
    if (prev == NULL || prev->next == NULL) {
      // Invalid previous node or node to delete
      return NULL;
    }
    Node *node_to_be_deleted = prev->next;
    prev->next = node_to_be_deleted->next;
    void *data = node_to_be_deleted->data;
    free(node_to_be_deleted);
    return data;
  }
}

//returnerer den sidste node på listen
Node *tail(Node *head) {
  Node *current = head;
  if (current) {
    Node *next = current->next;
    while (next) {
      current = current->next;
      next = current->next;
    }
    return current;
  }
  return current;
}