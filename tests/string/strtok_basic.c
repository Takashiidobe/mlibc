#include <string.h>

/* Validates strtok tokenizes input with repeated delimiters and updates state. */
int main(void) {
    char input[] = "alpha,beta,,gamma";

    char *tok = strtok(input, ",");
    if (!tok || strcmp(tok, "alpha") != 0) {
        return 1;
    }
    tok = strtok(NULL, ",");
    if (!tok || strcmp(tok, "beta") != 0) {
        return 2;
    }
    tok = strtok(NULL, ",");
    if (!tok || strcmp(tok, "gamma") != 0) {
        return 3;
    }
    if (strtok(NULL, ",") != NULL) {
        return 4;
    }

    return 0;
}
