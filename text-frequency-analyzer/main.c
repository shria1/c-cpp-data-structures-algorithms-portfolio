#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define WORD_BUF 128

typedef struct WordNode{
  char *word;
  int freq;
  struct WordNode* next;
} WordNode;
WordNode *lists[MAX_LEN + 1];
WordNode *create_node(const char *w) {
  WordNode *n = (WordNode *)malloc(sizeof(WordNode));
  n->word = strdup(w);
  n->freq = 1;
  n->next = NULL;
  return n;
}
void insert_word(const char *w){
  int len = strlen(w);
  if(len > MAX_LEN) return;
WordNode *curr = lists[len];
while(curr) {
  if(strcmp(curr->word, w)==0) {
    curr->freq++;
    return;
  }
  curr = curr->next;
}
WordNode *n = create_node(w);
n->next = lists[len];
lists[len] = n;
}
void sort_list(int len){
  if(!lists[len]) return;
  int swapped; 
  do{
    swapped = 0;
    WordNode *curr = lists[len];
    while(curr->next) {
      WordNode *a = curr;
      WordNode *b = curr->next;
      if(a->freq < b->freq || (a->freq == b->freq && strcmp(a->word, b->word) > 0)) {
        char *tw = a->word;
        int tf = a->freq;
        a->word= b->word;
        a->freq = b->freq;
        b->word = tw;
        b->freq = tf;
        swapped = 1;
      }
      curr = curr->next;
    }
  } while (swapped);
}
int main(int argc, char*argv[]){
  if(argc != 3) {
    fprintf(stderr, "Usage: %s input.txt output.txt\n", argv[0]);
    return 1;
  }
for (int i=0; i<=MAX_LEN; i++) {
  lists[i] = NULL; // this is to init. lists
}
FILE *sf = fopen("shakespeare-cleaned.txt", "r"); //to access + read shakespeare file
if (!sf) {
  perror("Cannot open shakespeare-cleaned.txt"); //error message
  return 1;
}
char buffer[WORD_BUF];
while(fgets(buffer, WORD_BUF, sf)) {
  buffer[strcspn(buffer, "\n")] = '\0';
  insert_word(buffer);
}
fclose(sf); //closing file
for (int i = 0; i<=MAX_LEN; i++){
  sort_list(i); //sort linked list individually
}
FILE *in = fopen(argv[1], "r");
FILE*out = fopen(argv[2], "w");
int length, rank;
while(fscanf(in, "%d %d", &length, &rank) == 2) {
  if (length < 0 || length > MAX_LEN || !lists[length]) {
    fprintf(out, "-\n");
    continue;
  }
WordNode *curr = lists[length];
int id = 0;
while(curr && id < rank) {
  curr = curr->next;
  id++;
}
if (curr) fprintf(out, "%s\n", curr->word);
else fprintf(out, "-\n");
}
fclose(in);
fclose(out);
return 0;
}
