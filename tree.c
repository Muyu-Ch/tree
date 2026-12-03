#include <stdio.h>
#include <dirent.h>
#include <string.h>

#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"

void tree(const char *path,int depth){
  DIR* dir = opendir(path);

  if (dir == NULL) {
    perror("opendir");
    return;
  }
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_name[0]=='.') {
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
      
      tree(subpath,depth+1);
    } else {
      printf("%s\n", entry->d_name);
    }
  }

  closedir(dir);
  return;
}

void tree_a(const char *path,int depth){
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
      if(entry->d_name[0]!='.'){
        tree_a(subpath,depth+1);
      }
    } else {
      printf("%s\n", entry->d_name);
    }
  }

  closedir(dir);
  return;
}

void tree_aa(const char *path,int depth){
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
      tree_aa(subpath,depth+1);
      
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
      tree_a(argv[1],0);
    }
    if (strcmp(argv[2],"-aa")==0){
      printf("%s\n",argv[1]);
      tree_aa(argv[1],0);
    }
  } 
  else if(argc==2) {
    printf("%s\n",argv[1]);
    tree(argv[1], 0);          
  }
  else{
    printf("%s\n",".");
    tree(".", 0); 
  }
  return 0;
}