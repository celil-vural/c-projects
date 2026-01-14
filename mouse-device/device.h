#ifndef C_PROJECTS_DEVICE_H
#define MAX_FILES 128
#define MAX_NAME  256
#include <linux/input.h>

#define C_PROJECTS_DEVICE_H
void get_code(const struct input_event *ie,char *code);
int getInputFileNames(char files[MAX_FILES][MAX_NAME]);
#endif //C_PROJECTS_DEVICE_H