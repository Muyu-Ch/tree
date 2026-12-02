#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

void tree(const char *path){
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
    if (entry->d_type == DT_DIR){
      printf("[DIR] %s\n", entry->d_name);

      char subpath[4096];

      snprintf(subpath, sizeof(subpath), "%s/%s",
             path, entry->d_name);

      tree(subpath);
    } else {
      printf("[FILE] %s\n", entry->d_name);
    }
  }

  closedir(dir);
  return;
}

int main(void) {
    tree("..");

    return 0;
}