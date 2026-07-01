#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#define STB_MALLOC_IMPLEMENTATION 
#define STBM_STATIC
#include "stb_malloc.h"
#include "parser.h"

#define MAX(x, y) (x < y ? y : x)
#define MIN(x, y) (x < y ? x : y)

#define HEAP_SIZE STBM_HEAP_SIZEOF + 1024*1024 
#define SQUARE_HEIGHT 400
#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500
#define POSX 0
#define POSY 0
#define MAX_N_RULES 10
#define MAX_L_RULES 100
#define MAX_N_ALPHA 10
#define MAX_N_CONSTANTS 20
/* #define n_constants 3 */
/* #define n_alpha 2 */
/* #define n_rules 2 */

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
  Node* tree;
  Vector2 center;
  Vector2* map;
  char alpha[MAX_N_ALPHA];
  char axiom;
  char constants[MAX_N_CONSTANTS];
  char rules[MAX_N_RULES + 1][MAX_L_RULES + 1];
  char* name;
  float angle;
  float animation_speed;
  float height;
  float length;
  float width;
  int order;
  size_t l_rules[MAX_N_RULES];
  size_t map_size;
  size_t n_alpha;
  size_t n_constants;
  size_t n_rules;
} CurveInfo;


void __prepare_ci_values(CurveInfo *ci, input *inp){
  ci->n_alpha = inp->n_alpha;
  ci->n_rules = inp->n_rules;
  ci->n_constants = inp->n_constants;
   
  memcpy(ci->l_rules, inp->l_rules, (sizeof(size_t)*ci->n_rules));
  memcpy(ci->alpha, inp->alpha, ci->n_alpha*sizeof(char));
  memcpy(ci->constants, inp->constants, ci->n_constants*sizeof(char));

  ci->angle = inp->deg * PI / 180;
  ci->axiom = inp->axiom;
  ci->name = "Lindemayer";
}

void __allocate_rules(CurveInfo *ci, input *inp) {
  size_t i = 0;
  while (i < ci->n_rules) {
    assert(inp->l_rules[i] < MAX_L_RULES);
    memcpy(ci->rules[i], inp->rules[i], inp->l_rules[i]);
    i++;
  }
}

int __contains(char x, const char *arr, size_t count) {
  for (size_t i = 0; i < count; i++)
    if (arr[i] == x)
      return 1;
  return 0;
}

int _char_to_index(char c) { return c - 'A'; }

Node *construct_tree(stbm_heap *pheap, int depth, char label, CurveInfo *ci) {

  Node *root = NULL;

  if(depth == 0){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;
    root->label = label;
    return root;
  }

  if(depth > 0 || !__contains(label, ci->alpha, ci->n_alpha)){
    root = (Node*)stbm_alloc(NULL, pheap, sizeof(Node), 0);
    if(!root) return NULL;

    root->label = label;
    if(depth > 0 && __contains(label, ci->alpha, ci->n_alpha)){
        int index = _char_to_index(label);
        root->n_children = ci->l_rules[index];
        root->children = (Node*)stbm_alloc(NULL, pheap, root->n_children * sizeof(Node), 0);

        for(size_t i = 0; i < root->n_children; i++){
            Node* child;
            if((child = construct_tree(pheap, depth-1, ci->rules[index][i], ci)) == NULL){
                continue;
            }
            root->children[i] = *child;
        }
    }
  }

  return root;
}

// does inorder traversal on grammar tree
void _scan_tree(Node* root, char* buf, size_t buf_size, int *ptr, CurveInfo *ci){

  if(!root->n_children){
    if (__contains(root->label, ci->constants, ci->n_constants) && *ptr < buf_size) {
        buf[*ptr] = root->label;
        (*ptr)++;
    }
    return;
  }

  for(int i = 0; i < root->n_children; i++){
    _scan_tree(&root->children[i], buf, buf_size, ptr, ci);
  }

}

size_t __order_n_string_size(CurveInfo *ci){
  size_t max_n_non_leaf = 0, max_n_leaf = 0;
  for(int i = 0; i < ci->n_rules; i++){
    int count = 0;
    for(int j = 0; j < ci->l_rules[i]; j++){
      // counts the number of alphabet in the rule = number of non_leaves
      count += __contains(ci->rules[i][j], ci->alpha, ci->n_alpha);
    }
    max_n_non_leaf = MAX(max_n_non_leaf, count);
    max_n_leaf = MAX(ci->l_rules[i] - count, max_n_leaf);
    
  }
  if(ci->order <= 0) return 1;
  return  (max_n_leaf)*((size_t)(pow(max_n_non_leaf, ci->order)) - 1)/(max_n_non_leaf - 1);
}

float step_size(int order){
  return SQUARE_HEIGHT * (1 << order);
  
}


void __create_map(char* turtle, size_t buf_size, CurveInfo *ci, Vector2 start, Vector2 facing){
  float ss = step_size(ci->order);
  ci->map[0] = start;
  size_t j = 1;
  float max_x = 0, max_y = 0;
  float min_x = 0, min_y = 0;

  for(int i = 0; i < buf_size; i++){
    if(!__contains(turtle[i], ci->constants, ci->n_constants))
         continue;
    switch (turtle[i]) {
    case 'a': facing = Vector2Rotate(facing, ci->angle);
                break;
    case 'b': facing = Vector2Rotate(facing, -ci->angle);
                break;
    default: ci->map[j] = Vector2Add(ci->map[j-1], Vector2Multiply((Vector2){ss, ss}, Vector2Normalize(facing)));
                max_x = MAX(max_x, ci->map[j].x); max_y = MAX(max_y, ci->map[j].y);
                min_x = MIN(min_x, ci->map[j].x); min_y = MIN(min_y, ci->map[j].y);
                j++;
                break;
    }
  }

  // number of points on map = number of forward steps + 1
  ci->map_size = j;
  ci->width = max_x - min_x;
  ci->height = max_y - min_y;
}

void __calculate_length(CurveInfo *ci){
  /* float l = SQUARE_HEIGHT*pow(2, ci->order) - pow(2, -ci->order); */
  float l = 0;
  int i = 0;
  while(i < ci->map_size - 1){
    l += Vector2Distance(ci->map[i], ci->map[i+1]);
    i++;
  }
  ci->length = l;
}

void __fit_map_in_square(CurveInfo *ci){

  const float w_factor = SQUARE_HEIGHT / (float)(ci->width);
  const float h_factor = SQUARE_HEIGHT / (float)(ci->height);


  for(int i = 0; i < ci->map_size; i++){
    ci->map[i].x *= w_factor;
    ci->map[i].y *= h_factor;
  }


  
}

Color shade(Color color, float shade){
  return (Color){
        .r = color.r * sin(PI*shade / 2),
        .g = color.g,
        .b = color.b * (1 - sin(PI*shade / 2)),
        .a = 200,
  };
}

void DrawLindenMayer(CurveInfo *ci, Color color, float t, float total){
  float l = 0, dl = Vector2Distance(ci->map[0], ci->map[1]);;
  float ratio_drawn; 
  size_t i = 0;
  
  for(i = 0; i < ci->map_size - 1 && l + dl <= total*t; i++){
    ratio_drawn = l / ci->length;
    DrawLineV(ci->map[i], ci->map[i+1], shade(color, ratio_drawn));
    dl = Vector2Distance(ci->map[i], ci->map[i+1]);
    l += dl;
  }

  if(i < ci->map_size - 1){
    float rem = t*total - l;
    Vector2 dest = Vector2Add(ci->map[i], Vector2Scale(Vector2Normalize(Vector2Subtract(ci->map[i+1], ci->map[i])), rem));
    ratio_drawn = (l + rem) / ci->length;
    DrawLineV(ci->map[i], dest, shade(color,  ratio_drawn));
    DrawCircleV(dest, 2, WHITE);
  }

}


Vector2 __map_center(Vector2* map, size_t map_size){
  Vector2 sum = {0, 0};
  for(int i = 0; i < map_size; i++) sum = Vector2Add(sum, map[i]);
  return Vector2Scale(sum, 1.0/map_size);
}

void __center_map(CurveInfo* ci){
  ci->center = __map_center(ci->map, ci->map_size);
  Vector2 screen_center = {WINDOW_WIDTH / 2.0, WINDOW_HEIGHT / 2.0};
  for(int i = 0; i < ci->map_size; i++) ci->map[i] = Vector2Add(ci->map[i], Vector2Subtract(screen_center, ci->center));
}

int main(int argc, char** argv){

  CurveInfo ci = {0};

  ci.order = atoi(argv[1]);
  ci.animation_speed = atof(argv[2]);
  if (argc < 4){
      fprintf(stderr, "Insufficient number of arguments. Use lindenmayer <degree> <speed> <rule definition>");
      return 1;
  }
  ci.order = atoi(argv[1]);
  assert(0 < ci.order);

  ci.animation_speed = atof(argv[2]);

  input inp = {0};
  allocate_inp(&inp, MAX_L_RULES, MAX_N_RULES, MAX_N_CONSTANTS);
  FILE *f = fopen(argv[3], "r");
  while (!feof(f)){
      readline(f, &inp); 
  }
  fclose(f);

  // prepare metadata
  __prepare_ci_values(&ci, &inp);
  // allocate rules
  __allocate_rules(&ci, &inp);

  // create heap for allocaing tree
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
  Node* root = construct_tree(pheap, ci.order, ci.axiom,  &ci);
  assert(root != NULL);
  ci.tree = root;

  // perform dfs on regular tree and read only leaf nodes
  int N = __order_n_string_size(&ci);
  char buf[N]; int ptr = 0;
  _scan_tree(ci.tree, buf, N, &ptr, &ci);

  // create vectors
  ci.map = malloc(sizeof(Vector2) * (N + 1));
  __create_map(buf, N, &ci, (Vector2){POSX, POSY}, (Vector2){1, 0});
  __fit_map_in_square(&ci);
  __calculate_length(&ci);

  __center_map(&ci);

  //draw curve
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, ci.name);
  SetTargetFPS(60);


  float t = 0, dt = (0.00001) + 0.00001 * ci.animation_speed * ci.animation_speed;
  while(!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLACK);

    DrawLindenMayer(&ci, WHITE, t, ci.length);

    EndDrawing();
   
    t += dt;
  }

  CloseWindow();
  deallocate_inp(&inp);
  stbm_free(NULL, pheap, NULL);
  free(storage);
  free(ci.map);

    
}
