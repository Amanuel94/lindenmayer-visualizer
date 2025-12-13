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
#define SQUARE_HEIGHT 400
#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500
#define POSX 0
#define POSY 0
#define n_constants 3
#define n_alpha 2
#define n_rules 2

// TODO: move this to file
static  char *rules[] = {"+BF.AFA.FB+-", ".AF+BFB+FA."};
static  float angle = PI/2;
static  size_t l_rules[n_rules] = {11, 11};
static  char alpha[n_alpha] =  {'A', 'B'};
static  char constants[n_constants] =  {'F', '.', '+'};
static  char axiom = 'A';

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

typedef struct curve_info {
  char* name;
  int order;
  float length;
  Vector2* map;
  size_t map_size;
  Node* tree;
  Vector2 center;
  char axiom;
  char *rules[n_rules];
  float angle;
  char alpha[n_alpha];
  char constants[n_constants];
} CurveInfo;


void __prepare_ci_values(CurveInfo *ci){
  for(int i = 0; i < n_rules; i++) ci->rules[i] = rules[i];
  for(int i = 0; i < n_alpha; i++) ci->alpha[i] = alpha[i];
  for(int i = 0; i < n_constants; i++) ci->constants[i] = constants[i];
  ci->angle = angle;
  ci->axiom = axiom;
  ci->name = "LindenMayer - Hilbert";
}

int contains(char x, const char *arr, size_t count) {
  for(size_t i = 0; i < count; i++)
    if(arr[i] == x) return 1;
  return 0;
}

int _char_to_index(char c) { return c - 'A'; }

Node* construct_tree(stbm_heap *pheap, int depth, char label){

  Node *root = NULL;

  if(depth == 0){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;
    root->label = label;
    return root;
  }

  if(depth > 0 || !contains(label, alpha, n_alpha)){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;

    root->label = label;
    if(depth > 0 && contains(label, alpha, n_alpha)){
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
  if(order == 0) return 1;
  return  7*((1 << 2*(order + 1)) - 1)/3;
}

float step_size(int order){
  return SQUARE_HEIGHT*pow(2, -order);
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
  float l = 0, dl = Vector2Distance(map[0], map[1]);;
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


Vector2 map_center(Vector2* map, size_t map_size){
  Vector2 sum = {0, 0};
  for(int i = 0; i < map_size; i++) sum = Vector2Add(sum, map[i]);
  return Vector2Scale(sum, 1.0/map_size);
}

void center_map(CurveInfo* ci){
  Vector2 screen_center = {WINDOW_WIDTH / 2.0, WINDOW_HEIGHT / 2.0};
  for(int i = 0; i < ci->map_size; i++) ci->map[i] = Vector2Add(ci->map[i], Vector2Subtract(screen_center, ci->center));
}

int main(int argc, char** argv){


  CurveInfo ci = {0};

  ci.order = (argc > 0) ? atoi(argv[1]) : 1;
  assert(0 < ci.order);

  // prepare metadata
  __prepare_ci_values(&ci);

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
  Node* root = construct_tree(pheap, ci.order, axiom);
  assert(root != NULL);
  ci.tree = root;

  // perform dfs on regular tree and read only leaf nodes
  int N = __order_n_string_size(ci.order);
  char buf[N]; int ptr = 0;
  _scan_tree(ci.tree, buf, N, &ptr);

  // create vectors
  ci.map_size = 1 << (2*(ci.order));
  ci.map = malloc(sizeof(Vector2) * ci.map_size);
  create_map(buf, ci.map, N, ci.order, (Vector2){POSX, POSY}, (Vector2){1, 0});
  ci.length = total_length(ci.order, SQUARE_HEIGHT);
  ci.center = map_center(ci.map, ci.map_size);
  center_map(&ci);

  //draw curve
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, ci.name);
  SetTargetFPS(60);

  float t = 0, dt = 0.01;
  while(!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLACK);

    DrawLindenMayer(ci.map, ci.map_size, WHITE, t, ci.length);

    EndDrawing();
   
    t += dt;
  }

  CloseWindow();
  free(ci.map);
  free(storage);
  stbm_free(NULL, pheap, NULL);
}
