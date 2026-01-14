#include "device.h"
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

void get_code(struct input_event *ie,char *code){
	switch (ie->code) {
            case REL_X:
				strcpy(code,"REL_X");
                break;
            case REL_Y:
				strcpy(code,"REL_Y");
                break;
            case REL_Z:
                strcpy(code,"REL_Z");
                break;
            case REL_RX:
            	strcpy(code,"REL_RX");
                break;
            case REL_RY:
                strcpy(code,"REL_RY");
                break;
            case REL_RZ:
                strcpy(code,"REL_RZ");
                break;
            case REL_WHEEL:
            	strcpy(code,"REL_WHEEL");
                break;
            case REL_HWHEEL:
				strcpy(code,"REL_HWHEEL");
				break;
            case REL_DIAL:
                strcpy(code,"REL_DIAL");
                break;
            case REL_MISC:
                strcpy(code,"REL_MISC");
                break;
            case BTN_LEFT:
                strcpy(code,"BTN_LEFT");
                break;
            case BTN_RIGHT:
                strcpy(code,"BTN_RIGHT");
                break;
            default:
                strcpy(code,"UNKNOWN");
                break;
	}
}
int getInputFileNames(char files[MAX_FILES][MAX_NAME]) {
    DIR *dir;
    struct dirent *entry;
    int count = 0;

    dir = opendir("/dev/input/by-id");
    if (!dir) {
        perror("opendir");
        return -1;
    }

    while ((entry = readdir(dir)) != NULL) {
        // . and .. skip
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        if (count >= MAX_FILES)
            break;

        strncpy(files[count], entry->d_name, MAX_NAME - 1);
        files[count][MAX_NAME - 1] = '\0';
        count++;
    }

    closedir(dir);
    return count;
}

int main() {
    char files[MAX_FILES][MAX_NAME];

    int fileCount = getInputFileNames(files);
    if (fileCount < 0) {
        fprintf(stderr, "Error reading directory\n");
        return 1;
    }
    for (int i = 0; i < fileCount; i++) {
        printf("[%d] %s\n", i, files[i]);
    }
    int index;
    printf("\nSelect a device: ");
    scanf("%d", &index);

    if (index < 0 || index >= fileCount) {
        printf("Invalid index!\n");
        return 1;
    }
    size_t len =strlen("/dev/input/by-id/") + strlen(files[index]) + 1;
    char *fullPath = malloc(len);
    if (!fullPath) {
        perror("malloc");
        return -1;
    }
    snprintf(fullPath, len,"/dev/input/by-id/%s", files[index]);
    printf("Opening device: %s\n", fullPath);
    int fd = open(fullPath,0, O_RDONLY);
    printf("Device opened with fd: %d\n", fd);
    free(fullPath);
    if (fd < 0) {
        perror("open");
        return 1;
    }
    struct input_event ie;
    while (1) {
        ssize_t n = read(fd, &ie, sizeof(ie));
        if (n == (ssize_t)sizeof(ie)) {
			char code[15];
        	get_code(&ie,code);
			printf("Event: time %ld.%06ld, type %d, code %s, value %d\n",
                   ie.time.tv_sec, ie.time.tv_usec, ie.type, code, ie.value);
        }

    }
    close(fd);
    return 0;
}
