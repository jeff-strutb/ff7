/* no_programs.c: the game starts no other program. SDL can, for a web page or a message box by zenity, and nothing here asks
 * it to: what it would call is this, which says that it cannot be done. SDL's own message box comes in its place. */
#include <errno.h>
#include <spawn.h>
#include <sys/types.h>
#include <unistd.h>

#pragma GCC visibility push(hidden)     /* (only SDL's in this program: not the system's libraries) */

int posix_spawnp(pid_t *pid, const char *file, const posix_spawn_file_actions_t *actions, const posix_spawnattr_t *attr,
                 char *const argv[], char *const envp[])
{
    (void)pid, (void)file, (void)actions, (void)attr, (void)argv, (void)envp;
    return ENOSYS;
}

pid_t vfork(void)
{
    errno = ENOSYS;
    return -1;
}

#pragma GCC visibility pop
