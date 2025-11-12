#include <mlibc/sys.h>
#include <mlibc/testing.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

struct stdio_session {
  int parent_to_child[2];
  int child_to_parent[2];
  int stdout_pipe[2];
  int stderr_pipe[2];
  long child_pid;
};

struct child_message {
  int step_index;
  int fn_result;
};

static int verify_stream(int fd, const char *expected, size_t expected_len) {
  size_t consumed = 0;
  char buffer[128];

  while (consumed < expected_len) {
    size_t remaining = expected_len - consumed;
    size_t to_read = remaining < sizeof(buffer) ? remaining : sizeof(buffer);
    ssize_t chunk = read(fd, buffer, to_read);
    if (chunk <= 0) {
      return -1;
    }
    for (ssize_t i = 0; i < chunk; ++i) {
      char expected_ch = expected[consumed + i];
      if (buffer[i] != expected_ch) {
        return -2;
      }
    }
    consumed += (size_t)chunk;
  }

  return 0;
}

static int pipes_open(int pipes[2]) { return pipe(pipes) == 0; }

static void close_pipe(int fds[2]) {
  close(fds[0]);
  close(fds[1]);
}

static int child_send(struct stdio_session *session,
                      struct child_message *msg) {
  ssize_t written = write(session->child_to_parent[1], msg, sizeof(*msg));
  return written == sizeof(*msg) ? 0 : -1;
}

static int child_recv(struct stdio_session *session,
                      struct child_message *msg) {
  ssize_t got = read(session->parent_to_child[0], msg, sizeof(*msg));
  return got == sizeof(*msg) ? 0 : -1;
}

static int parent_send(struct stdio_session *session,
                       struct child_message *msg) {
  ssize_t written = write(session->parent_to_child[1], msg, sizeof(*msg));
  return written == sizeof(*msg) ? 0 : -1;
}

static int parent_recv(struct stdio_session *session,
                       struct child_message *msg) {
  ssize_t got = read(session->child_to_parent[0], msg, sizeof(*msg));
  return got == sizeof(*msg) ? 0 : -1;
}

static int setup_session(struct stdio_session *session) {
  if (!pipes_open(session->parent_to_child)) {
    return -1;
  }
  if (!pipes_open(session->child_to_parent)) {
    close_pipe(session->parent_to_child);
    return -1;
  }
  if (!pipes_open(session->stdout_pipe)) {
    close_pipe(session->parent_to_child);
    close_pipe(session->child_to_parent);
    return -1;
  }
  if (!pipes_open(session->stderr_pipe)) {
    close_pipe(session->parent_to_child);
    close_pipe(session->child_to_parent);
    close_pipe(session->stdout_pipe);
    return -1;
  }
  return 0;
}

static void cleanup_session(struct stdio_session *session) {
  close_pipe(session->parent_to_child);
  close_pipe(session->child_to_parent);
  close_pipe(session->stdout_pipe);
  close_pipe(session->stderr_pipe);
}

static int child_loop(struct stdio_session *session,
                      const struct __mlibc_stdio_step *steps, int step_count) {
  close(session->parent_to_child[1]);
  close(session->child_to_parent[0]);
  close(session->stdout_pipe[0]);
  close(session->stderr_pipe[0]);

  if (dup2(session->stdout_pipe[1], 1) < 0) {
    __mlibc_exit(16);
  }
  if (dup2(session->stderr_pipe[1], 2) < 0) {
    __mlibc_exit(17);
  }
  close(session->stdout_pipe[1]);
  close(session->stderr_pipe[1]);

  struct child_message msg;
  for (;;) {
    if (child_recv(session, &msg) < 0) {
      __mlibc_exit(18);
    }
    if (msg.step_index < 0) {
      break;
    }
    if (msg.step_index >= step_count) {
      __mlibc_exit(19);
    }
    const struct __mlibc_stdio_step *step = &steps[msg.step_index];
    if (!step->fn) {
      __mlibc_exit(20);
    }
    msg.fn_result = step->fn(step->ctx);
    if (child_send(session, &msg) < 0) {
      __mlibc_exit(21);
    }
  }

  __mlibc_exit(0);
}

static int parent_loop(struct stdio_session *session,
                       const struct __mlibc_stdio_step *steps, int step_count) {
  close(session->parent_to_child[0]);
  close(session->child_to_parent[1]);
  close(session->stdout_pipe[1]);
  close(session->stderr_pipe[1]);

  struct child_message msg;
  for (int i = 0; i < step_count; ++i) {
    msg.step_index = i;
    if (parent_send(session, &msg) < 0) {
      return 22;
    }
    if (parent_recv(session, &msg) < 0) {
      return 23;
    }
    if (msg.fn_result != 0) {
      return 24;
    }
    const struct __mlibc_stdio_step *step = &steps[i];
    const char *expected_stdout =
        step->expected_stdout ? step->expected_stdout : "";
    const char *expected_stderr =
        step->expected_stderr ? step->expected_stderr : "";
    size_t stdout_len = strlen(expected_stdout);
    size_t stderr_len = strlen(expected_stderr);
    int stdout_rc =
        verify_stream(session->stdout_pipe[0], expected_stdout, stdout_len);
    if (stdout_rc != 0) {
      return 25;
    }
    int stderr_rc =
        verify_stream(session->stderr_pipe[0], expected_stderr, stderr_len);
    if (stderr_rc != 0) {
      return 26;
    }
  }

  msg.step_index = -1;
  if (parent_send(session, &msg) < 0) {
    return 27;
  }

  int status = 0;
  if (wait4(session->child_pid, &status, 0, NULL) < 0) {
    return 28;
  }
  if (!WIFEXITED(status)) {
    return 29;
  }
  if (WEXITSTATUS(status) != 0) {
    return 30;
  }

  return 0;
}

int __mlibc_expect_stdio(const struct __mlibc_stdio_step *steps,
                         int step_count) {
  if (!steps || step_count <= 0) {
    return 1;
  }

  struct stdio_session session;
  if (setup_session(&session) < 0) {
    return 2;
  }

  pid_t pid = fork();
  if (pid < 0) {
    cleanup_session(&session);
    return 3;
  }

  session.child_pid = pid;
  int rc;
  if (pid == 0) {
    child_loop(&session, steps, step_count);
    __builtin_unreachable();
  } else {
    rc = parent_loop(&session, steps, step_count);
    cleanup_session(&session);
  }

  return rc;
}
