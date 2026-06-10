#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned parse_seconds_arg(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (strcmp(argv[i], "--seconds") == 0) {
            int seconds = atoi(argv[i + 1]);
            return seconds > 0 ? (unsigned)seconds : 0;
        }
    }

    return 0;
}

int main(int argc, char** argv) {
    const unsigned seconds = parse_seconds_arg(argc, argv);

    if (!glfwInit()) {
        fprintf(stderr, "glfwInit failed\n");
        return 1;
    }

    GLFWwindow* window = glfwCreateWindow(
        800,
        480,
        "TAFW GLFW research window",
        NULL,
        NULL
    );

    if (window == NULL) {
        fprintf(stderr, "glfwCreateWindow failed\n");
        glfwTerminate();
        return 1;
    }

    double close_at = seconds > 0 ? glfwGetTime() + seconds : 0.0;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (close_at != 0.0 && glfwGetTime() >= close_at) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
