/*
 * Homework 12
 * Timothy Murray
 */

#include "hw12.h"

#include <assert.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

/*
 * Function to print the internal data of a spellbook_t struct passed as a void
 * pointer to standard out.
 */

void print_spellbook(void *p) {
  spellbook_t *ptr = (spellbook_t *) p;
  assert(ptr && ptr->title);
  printf("Title: %s\nSpell Count: %d\nArcane Density: %.2f\n"
         "Year Written: %04d\n",
         ptr->title, ptr->spell_count, ptr->arcane_density, ptr->year_written);
} /* print_spellbook() */

/*
 * Function to print the internal data of an ai_core_t struct passed as a void
 * pointer to standard out.
 */

void print_ai_core(void *p) {
  ai_core_t *ptr = (ai_core_t *) p;
  assert(ptr && ptr->model_id);
  printf("Model ID: %s\nProcessor Speed: %.2f\nNumber of Algorithms: %d\n"
         "Firmware Version: %d\n",
         ptr->model_id, ptr->processor_speed, ptr->num_algorithms,
         ptr->firmware_version);
} /* print_ai_core() */

/*
 * Function to print a tree node by dynamically dispatching the print function
 * stored in the node on the data stored in the node
 */

void print_node(node_t *n_ptr) {
  assert(n_ptr && n_ptr->data && n_ptr->print);
  (n_ptr->print)(n_ptr->data);
} /* print_node() */

/*
 * Function to recursively print the tree using an in-order traversal
 */

void print_tree(node_t *root) {
  if (!root) {
    return;
  }
  print_tree(root->left_child);
  print_node(root);
  print_tree(root->right_child);
} /* print_tree() */

/*
 * This function allocates space for a new node and fills all the
 * fields of the struct with the parameters passed in. All parameters
 * must not be NULL.
 */

void create_node(node_t **node, void *data, void (*print)(void *),
                 void (*delete)(void **), int (*compare)(void*, void*)) {
  assert(node != NULL);
  assert(*node == NULL);
  assert(data != NULL);
  assert(print != NULL);
  assert(delete != NULL);
  assert(compare != NULL);

  node_t *new_node = NULL;
  new_node = malloc(sizeof(node_t));
  assert(new_node != NULL);

  new_node->left_child = NULL;
  new_node->right_child = NULL;
  new_node->data = data;
  new_node->print = print;
  new_node->delete = delete;
  new_node->compare = compare;

  *node = new_node;
} /* create_node() */

/*
 * This function deletes the node that is being pointed to by the
 * double pointer. The delete function is used to delete the node
 * which is a callback. The pointer is then set to NULL and the
 * node itself is freed.
 */

void delete_node(node_t **node) {
  assert(node != NULL);
  assert(*node != NULL);
  assert((*node)->left_child == NULL);
  assert((*node)->right_child == NULL);

  (*node)->delete(&((*node)->data));
  free(*node);

  *node = NULL;
} /* delete_node() */

/*
 * This function recursively inserts a node into the tree from the root.
 * It uses the compare callback function to help traverse on where
 * to insert the new node.
 */

void insert_node(node_t **root, node_t *node) {
  assert(root != NULL);
  assert(node != NULL);

  if (*root == NULL) {
    *root = node;
    return;
  }

  if ((*root)->compare((*root)->data, node->data) >= 0) {
    insert_node(&(*root)->left_child, node);
  }
  else {
    insert_node(&(*root)->right_child, node);
  }
} /* insert_node() */

/*
 * This is a helper function that is recursively called to find the
 * total number of nodes in the tree that match the target using
 * the compare callback function.
 */

void matching_nodes(node_t *node, void *target, int *count) {
  if (node == NULL) {
    return;
  }

  if (node->compare(node->data, target) == 0) {
    (*count)++;
  }

  matching_nodes(node->left_child, target, count);
  matching_nodes(node->right_child, target, count);
} /* matching_nodes() */

/*
 * This is a helper function that is recursively called to add the nodes
 * to the array that is passed into the function. It utilizes the same
 * apporach to the matching_nodes helper function except it adds the
 * matching nodes to the dynamically allocated array.
 */

void add_nodes(node_t *node, void *target, node_t **array, int *index) {
  if (node == NULL) {
    return;
  }

  if (node->compare(node->data, target) == 0) {
    array[*index] = node;
    (*index)++;
  }

  add_nodes(node->left_child, target, array, index);
  add_nodes(node->right_child, target, array, index);
} /* add_nodes() */

/*
 * This function finds all the nodes that match the target and returns
 * them in a dynamically allocated array. It loops through once, finding
 * how many are matches, allocates space for the array, and loops again
 * but this time adding them all to the array.
 */

node_t **find_nodes(node_t *node, void *target, int *count) {
  assert(node != NULL);
  assert(target != NULL);
  assert(count != NULL);

  *count = 0;
  matching_nodes(node, target, count);
  if (*count == 0) {
    return NULL;
  }

  node_t **array = malloc(*count * sizeof(node_t *));
  assert(array != NULL);

  int index = 0;
  add_nodes(node, target, array, &index);
  return array;
} /* find_nodes() */

/*
 * This function deletes the entire tree that is pointed to by the
 * double pointer. It recursively deletes the data and then frees
 * the node itself and sets the *node to NULL.
 */

void delete_tree(node_t **node) {
  assert(node != NULL);

  if (*node == NULL) {
    return;
  }

  delete_tree(&(*node)->left_child);
  delete_tree(&(*node)->right_child);

  (*node)->delete(&(*node)->data);
  free(*node);
  *node = NULL;
} /* delete_tree() */

/*
 * This function removes the node that is in the tree pointed to by the
 * double pointer. It takes 4 cases into consideration. If the node has
 * both children not NULL, the node only has a left child, the node only
 * has a right child, and if the node has no children.
 */

void remove_node(node_t **root, node_t *node) {
  assert(root != NULL);
  assert(*root != NULL);
  assert(node != NULL);

  node_t *current = *root;
  node_t *parent = NULL;

  while ((current != NULL) && (current != node)) {
    parent = current;
    int cmp = current->compare(current->data, node->data);
    if (cmp >= 0) {
      current = current->left_child;
    }
    else {
      current = current->right_child;
    }
  }

  if (current == NULL) {
    return;
  }

  if ((current->right_child != NULL) && (current->left_child != NULL)) {
    node_t *prev = current->left_child;
    node_t *temp_parent = current;

    while (prev->right_child != NULL) {
      temp_parent = prev;
      prev = prev->right_child;
    }

    if (temp_parent == current) {
      prev->right_child = current->right_child;
    }
    else {
      temp_parent->right_child = prev->left_child;
      prev->left_child = current->left_child;
      prev->right_child = current->right_child;
    }

    if (parent == NULL) {
      *root = prev;
    }
    else if (parent->left_child == current) {
      parent->left_child = prev;
    }
    else {
      parent->right_child = prev;
    }
  }
  else if (current->left_child != NULL) {
    if (parent == NULL) {
      *root = current->left_child;
    }
    else if (parent->left_child == current) {
      parent->left_child = current->left_child;
    }
    else {
      parent->right_child = current->left_child;
    }
  }
  else if (current->right_child != NULL) {
    if (parent == NULL) {
      *root = current->right_child;
    }
    else if (parent->left_child == current) {
      parent->left_child = current->right_child;
    }
    else {
      parent->right_child = current->right_child;
    }
  }
  else {
    if (parent == NULL) {
      *root = NULL;
    }
    else if (parent->left_child == current) {
      parent->left_child = NULL;
    }
    else {
      parent->right_child = NULL;
    }
  }

  current->left_child = NULL;
  current->right_child = NULL;
  delete_node(&current);
} /* remove_node() */

/*
 * This function allocates space for a new spellbook and fills all the
 * fields with the data that is passed as parameters.
 */

void create_spellbook(void **spellbook, const char *title, int count,
                      float density, int year) {
  assert(spellbook != NULL);
  assert(*spellbook == NULL);
  assert(title != NULL);

  spellbook_t *new_spellbook = NULL;
  new_spellbook = malloc(sizeof(spellbook_t));
  assert(new_spellbook != NULL);

  new_spellbook->title = malloc(strlen(title) + 1);
  assert(new_spellbook->title != NULL);
  strcpy(new_spellbook->title, title);

  new_spellbook->spell_count = count;
  new_spellbook->arcane_density = density;
  new_spellbook->year_written = year;

  *spellbook = (void *)new_spellbook;
} /* create_spellbook() */

/*
 * This function simply frees the data associated with the book
 * pointed to by the double pointer and then frees itself
 * setting the double pointer to NULL.
 */

void delete_spellbook(void **book) {
  assert(book != NULL);
  assert(*book != NULL);

  spellbook_t *spellbook = (spellbook_t *)*book;

  free(spellbook->title);
  free(spellbook);
  *book = NULL;
} /* delete_spellbook() */

/*
 * This function compares two spellbooks using a formula to compare them.
 * If the first one is more than the second, 1 is returned. If the first
 * one is less than the second, -1 is returned. If they are equal then
 * 0 is returned.
 */

int compare_spellbooks(void *b1, void *b2) {
  assert(b1 != NULL);
  assert(b2 != NULL);

  spellbook_t *book1 = (spellbook_t *)b1;
  spellbook_t *book2 = (spellbook_t *)b2;

  float book1_cmp = ((book1->arcane_density) * (book1->spell_count)) /
                     ((float)(CURRENT_YEAR - book1->year_written + 1));
  float book2_cmp = ((book2->arcane_density) * (book2->spell_count)) /
                     ((float)(CURRENT_YEAR - book2->year_written + 1));

  if (book1_cmp > book2_cmp) {
    return 1;
  }
  else if (book1_cmp < book2_cmp) {
    return -1;
  }
  else {
    return 0;
  }
} /* compare_spellbooks() */

/*
 * This function compares two ai_cores. It uses a formula to calculate
 * this. If the first one is greater than the second, 1 is returned.
 * If the first one is less than the second, -1 is returned. If they are
 * equal than 0 is returned.
 */

int compare_ai_cores(void *ai_1, void *ai_2) {
  assert(ai_1 != NULL);
  assert(ai_2 != NULL);

  ai_core_t *ai1 = (ai_core_t *)ai_1;
  ai_core_t *ai2 = (ai_core_t *)ai_2;

  float ai1_cmp = ((ai1->processor_speed) * (ai1->num_algorithms)) /
                   ((float)(CURRENT_YEAR - ai1->firmware_version + 1));
  float ai2_cmp = ((ai2->processor_speed) * (ai2->num_algorithms)) /
                   ((float)(CURRENT_YEAR - ai2->firmware_version + 1));

  if (ai1_cmp > ai2_cmp) {
    return 1;
  }
  else if (ai1_cmp < ai2_cmp) {
    return -1;
  }
  else {
    return 0;
  }
} /* compare_ai_cores() */

/*
 * This function allocates space for a new ai_core_t struct. It fills all
 * the fields with the parameters that were passed in and casts it to a
 * *void at the end and sets the double pointer to the newly allocated struct.
 */

void create_ai_core(void **ai, const char *id, float speed,
                    int num, int version) {
  assert(ai != NULL);
  assert(*ai == NULL);
  assert(id != NULL);

  ai_core_t *new_ai = NULL;
  new_ai = malloc(sizeof(ai_core_t));
  assert(new_ai != NULL);

  new_ai->model_id = malloc(strlen(id) + 1);
  assert(new_ai->model_id != NULL);
  strcpy(new_ai->model_id, id);

  new_ai->processor_speed = speed;
  new_ai->num_algorithms = num;
  new_ai->firmware_version = version;

  *ai = (void *)new_ai;
} /* create_ai_core() */

/*
 * This function simply deletes the ai_core_t struct that is being
 * pointed to by the double pointer. It first frees all associated data
 * and then frees the struct itself. Then the double pointer is pointing
 * to NULL.
 */

void delete_ai_core(void **ai) {
  assert(ai != NULL);
  assert(*ai != NULL);

  ai_core_t *temp = (ai_core_t *)*ai;

  free(temp->model_id);
  free(temp);
  *ai = NULL;
} /* delete_ai_core() */