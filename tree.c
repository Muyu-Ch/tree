#include <stdio.h>
#include <dirent.h>
#include <string.h>

#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"

typedef enum {
    NORMAL,
    SHOW_HIDDEN,
    RECURSE_HIDDEN
} TreeMode;

void tree(const char *path,int depth,TreeMode mode){
  DIR* dir = opendir(path);

  if (dir == NULL) {
    perror("opendir");
    return;
  }
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, ".") == 0 ||
        strcmp(entry->d_name, "..") == 0) {
      continue;
    }
        
    if (mode==NORMAL && entry->d_name[0]=='.') {
      continue;
    }

    if(depth>0){
      for (int i = 0; i < depth-1; i++) {
        printf("   ");
      }
      printf("|--");
    }
    if (entry->d_type == DT_DIR){
      printf(BLUE "%s" RESET "\n", entry->d_name);

      char subpath[4096];

      snprintf(subpath, sizeof(subpath), "%s/%s",
             path, entry->d_name);
      if(mode==SHOW_HIDDEN){
        tree(subpath,depth+1,SHOW_HIDDEN);
      }
      if(mode==NORMAL){
        tree(subpath,depth+1,NORMAL);
      }
      if(mode==RECURSE_HIDDEN && entry->d_name[0]!='.'){
        tree(subpath,depth+1,RECURSE_HIDDEN);
      }
      
    } else {
      printf("%s\n", entry->d_name);
    }
  }

  closedir(dir);
  return;
}

int main(int argc, char *argv[]) {
  if (argc == 3) {
    if (strcmp(argv[2],"-a") == 0){
      printf("%s\n",argv[1]);
      tree(argv[1],0,RECURSE_HIDDEN);
    }
    if (strcmp(argv[2],"-aa")==0){
      printf("%s\n",argv[1]);
      tree(argv[1],0,SHOW_HIDDEN);
    }
  } 
  else if(argc==2) {
    printf("%s\n",argv[1]);
    tree(argv[1], 0,NORMAL);          
  }
  else{
    printf("%s\n",".");
    tree(".", 0,NORMAL); 
  }
  return 0;
}