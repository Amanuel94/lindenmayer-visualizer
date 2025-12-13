#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#define STB_MALLOC_IMPLEMENTATION 
#include "stb_malloc.h"

#define HEAP_SIZE STBM_HEAP_SIZEOF + 1024*1024 
#define n_constants 3
#define n_alpha 2

static const char *rules[] = {"+BF.AFA.FB+", ".AF+BFB+FA."};
static const float angle = PI/2;
static const size_t l_rules[2] = {11, 11};
static const char alpha[n_alpha] =  {'A', 'B'};
static const char constants[n_constants] =  {'F', '.', '+'};
static const char axiom = 'A';


/* static const char *rules[] = {"BF+AF+B", "AF.BF.A"}; */
/* static const float angle = PI/2; */
/* static const size_t l_rules[2] = {7, 7}; */
/* static const char alpha[n_alpha] =  {'A', 'B'}; */
/* static const char constants[n_constants] =  {'F', '.', '+'}; */
/* static const char axiom = 'A'; */



static void * lm__alloc(void *context, size_t size, size_t *outsize)
{
   void *p = malloc(size);
   return p;
}

static void lm__free(void *context, void *ptr)
{
   free(ptr);
}

typedef struct node {
  char label;
  size_t n_children;
  struct node* children;
} Node;


int contains(char x, const char *arr, size_t count) {
  for(size_t i = 0; i < count; i++)
    if(arr[i] == x) return 1;
  return 0;
}

int _char_to_index(char c) { return c - 'A'; }

Node* construct_tree(stbm_heap *pheap, int depth, char label){

  Node *root = NULL;

  if(depth == 1){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;
    root->label = label;
    return root;
  }

  if(depth > 1 || !contains(label, alpha, n_alpha)){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;

    root->label = label;
    if(depth > 1 && contains(label, alpha, n_alpha)){
        int index = _char_to_index(label);
        root->n_children = l_rules[index];
        root->children = (Node*)stbm_alloc(NULL, pheap, root->n_children * sizeof(Node), 0);

        for(int i = 0; i < root->n_children; i++){
        Node* child;
        if((child = construct_tree(pheap, depth-1, rules[index][i])) == NULL){
            continue;
        }

        root->children[i] = *child;
        }
    }
  }

  return root;
}

void _scan_tree(Node* root, char* buf, size_t buf_size, int *ptr){

  if(!root->n_children){
    if (contains(root->label, constants, n_constants) && *ptr < buf_size) {
        buf[*ptr] = root->label;
        (*ptr)++;
    }
    return;
  }

  for(int i = 0; i < root->n_children; i++){
    _scan_tree(&root->children[i], buf, buf_size, ptr);
  }

}

int __order_n_string_size(int order){
  if(order == 1) return 1;
  return  7*((1 << 2*(order-1)) - 1)/3;
}

float step_size(int order){
  return 700*pow(2, -order);
}


void create_map(char* turtle, Vector2* map, size_t buf_size, int order, Vector2 start, Vector2 facing){
  float ss = step_size(order);
  map[0] = start;
  size_t j = 1;

  for(int i = 0; i < buf_size; i++){
    switch (turtle[i]) {
      case '+': facing = Vector2Rotate(facing, angle);
                break;
      case '.': facing = Vector2Rotate(facing, -angle);
                break;
      case 'F': map[j] = Vector2Add(map[j-1], Vector2Multiply((Vector2){ss, ss}, Vector2Normalize(facing)));
                j++;
                break;
    }
  }
}

float total_length(int order, float s){
  return s*pow(2, order) - pow(2, -order);
}

Color shade(Color color, char shade){
  return (Color){
        .r = color.r / shade,
        .g = color.g / shade,
        .b = color.b / shade,
        .a = color.a / shade,
  };
}

void DrawLindenMayer(Vector2* map, size_t count, Color color, float t, float total){
  float l = 0, dl = 0;
  int i = 0;
  
  for(i = 0; i < count - 1 && l + dl <= total*t; i++){
    DrawLineV(map[i], map[i+1], color);
    dl = Vector2Distance(map[i], map[i+1]);
    l += dl;
  }

  if(i < count - 1){
    float rem = t*total - l;
    Vector2 dest = Vector2Add(map[i], Vector2Scale(Vector2Normalize(Vector2Subtract(map[i+1], map[i])), rem));
    DrawLineV(map[i], dest, color);
  }
}

int main(void){

  int order = 7;

  // create arena for allocaing tree
  void* storage = malloc(HEAP_SIZE);
  assert(storage != NULL);
  stbm_heap_config hc = {0};
  hc.system_alloc = lm__alloc;
  hc.system_free  = lm__free;
  hc.user_context = NULL;
  hc.minimum_alignment = 0;
  stbm_heap* pheap = stbm_heap_init(storage, HEAP_SIZE, &hc);
  assert(pheap != NULL);

  // construct regular tree 
  Node* root = construct_tree(pheap, order, axiom);
  assert(root != NULL);

  // perform dfs on regular tree and read only leaf nodes
  int N = __order_n_string_size(order);
  char buf[N]; int ptr = 0;
  _scan_tree(root, buf, N, &ptr);

  // create vectors
  size_t count = 1 << (2*(order-1));
  Vector2 *map = malloc(sizeof(Vector2) * count);
  create_map(buf, map, N, order, (Vector2){40, 40}, (Vector2){1, 0});
  float total_len = total_length(order, 700);

  //draw curve
  InitWindow(500, 500, "LindenMayer - Hilbert");
  SetTargetFPS(60);

  float t = 0, dt = 0.001;
  while(!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLACK);

    DrawLindenMayer(map, count, WHITE, t, total_len);

    EndDrawing();
   
    t += dt;
  }

  CloseWindow();
  free(map);
  stbm_free(NULL, pheap, NULL);
}

