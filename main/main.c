// Lupi Zsh Addons v1.2.1
// Command-line aliases and dispatch

#include "shell_utils.h"
#include "script_manager.h"
#include "output.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <time.h>

static const char* normalize_command( const char* value ) {
    if ( value == NULL ) {
        return "";
    }

    if ( strcmp( value, "-h" ) == 0 || strcmp( value, "--help" ) == 0 ) {
        return "help";
    }
    if ( strcmp( value, "-v" ) == 0 || strcmp( value, "--version" ) == 0 ) {
        return "version";
    }
    if ( strcmp( value, "-s" ) == 0 ) {
        return "script";
    }
    if ( strcmp( value, "ca" ) == 0 ) {
        return "create";
    }
    if ( strcmp( value, "ed" ) == 0 ) {
        return "edit";
    }
    if ( strcmp( value, "rn" ) == 0 ) {
        return "rename";
    }
    if ( strcmp( value, "rm" ) == 0 ) {
        return "remove";
    }
    if ( strcmp( value, "ls" ) == 0 ) {
        return "list";
    }

    return value;
}

int main( int argc, char* argv[] ) {
    if ( get_os_type() == 0 ) { return 1; }

    if ( argc < 2 ) {
        if ( get_os_type() == 9 ) {
            fprintf( stderr, "%s Lupi Zsh Addons v1.2.1\nUse:\n"
                "  Default tools:\n"
                "   help / -h - the command list\n"
                "   cache - the terminal cache size and clean it\n"
                "   new - start new terminal session\n"
                "   newc - start new terminal session in current directory\n"
                "   space - show disk usage of home directory\n"
                "\n"
                "  Environment tools:\n"
                "   hist - the command history of your terminal\n"
                "   Usage: rc [option] - show or edit .zshrc\n"
                "     Options:\n"
                "      view - show .zshrc contents\n"
                "      edit - edit .zshrc using nano\n"
                "   Usage: script / -s [option] [script name]\n"
                "     Options:\n"
                "      edit / e [script name] - edit your script using nano\n"
                "      rename / rn [old script name] [new script name] - rename your script\n"
                "      remove / rm [script name] - remove your script\n"
                "      list / ls - return a list of your scripts\n"
                "      create / a [script name] [.sh file path] - create or copy a script\n"
                "     Repository: https://github.com/0netervezer0/Lupi-Zsh-Addons\n", FLAG_WARN );
            return 1;
        } else {
            fprintf( stderr, "%s Lupi Zsh Addons v1.2.1\nUse:\n"
                "  Default tools:\n"
                "   help / -h - the command list\n"
                "   cache - the terminal cache size and clean it\n"
                "   space - show disk usage of home directory\n"
                "\n"
                "  Environment tools:\n"
                "   hist - the command history of your terminal\n"
                "   Usage: rc [option] - show or edit .zshrc\n"
                "     Options:\n"
                "      view - show .zshrc contents\n"
                "      edit - edit .zshrc using nano\n"
                "   Usage: script / -s [option] [script name]\n"
                "     Options:\n"
                "      edit   / ed [script name] - edit your script using nano\n"
                "      rename / rn [old script name] [new script name] - rename your script\n"
                "      remove / rm [script name] - remove your script\n"
                "      list   / ls - return a list of your scripts\n"
                "      create / ca [script name] [.sh file path] - create or copy a script\n"
                "     Repository: https://github.com/0netervezer0/Lupi-Zsh-Addons\n", FLAG_WARN );
            return 1;
        }
    }

    // Resolve aliases before dispatch. Only the script subcommands use scriptCmd.
    const char* cmd = normalize_command( argv[1] );
    const char* scriptCmd = argc >= 3 ? normalize_command( argv[2] ) : "";

    if ( strcmp( cmd, "space" ) == 0 ) {
        show_disk_space();

    } else if ( strcmp( cmd, "script" ) == 0 ) {
        if ( strcmp( scriptCmd, "create" ) == 0 ) {
            if ( argc == 5 ) return script_create( argv[3], argv[4] );
            if ( argc == 4 ) return script_create_empty( argv[3] );
            fprintf( stderr, "%s Usage: lupi script create <name> [file.sh]\n", FLAG_WARN );
        } else if ( strcmp( scriptCmd, "edit" ) == 0 ) {
            if ( argc == 4 ) return script_edit( argv[3] );
            fprintf( stderr, "%s Usage: lupi script edit <name>\n", FLAG_WARN );
        } else if ( strcmp( scriptCmd, "rename" ) == 0 ) {
            if ( argc == 5 ) return script_rename( argv[3], argv[4] );
            fprintf( stderr, "%s Usage: lupi script rename <old-name> <new-name>\n", FLAG_WARN );
        } else if ( strcmp( scriptCmd, "remove" ) == 0 ) {
            if ( argc == 4 ) return script_remove( argv[3] );
            fprintf( stderr, "%s Usage: lupi script remove <name>\n", FLAG_WARN );
        } else if ( strcmp( scriptCmd, "list" ) == 0 ) {
            if ( argc == 3 ) return script_list();
            fprintf( stderr, "%s Usage: lupi script list\n", FLAG_WARN );
        } else {
            fprintf( stderr, "%s Usage: lupi script <create|edit|rename|remove|list>\n", FLAG_WARN );
        }
        return 1;

    } else if ( strcmp( cmd, "rc" ) == 0 ) {
        if ( argc == 3 ) {
            if ( strcmp( argv[2], "view" ) == 0 ) {
                view_zshrc();
            } else if ( strcmp( argv[2], "edit" ) == 0 ) {
                edit_zshrc();
            } else {
                fprintf( stderr, "%s Usage: lupi rc [option] \n"
                "  Options:\n"
                "   view - show .zshrc contents\n"
                "   edit - edit .zshrc using nano\n", FLAG_WARN );
            }
        } else {
            fprintf( stderr, "%s Usage: lupi rc [option] \n"
                "  Options:\n"
                "   view - show .zshrc contents\n"
                "   edit - edit .zshrc using nano\n", FLAG_WARN );
        }

    } else if ( strcmp( cmd, "new" ) == 0 ) {
        if ( get_os_type() == 9 ) {
            start_terminal_session();
        }

    } else if ( strcmp( cmd, "newc" ) == 0 ) {
        if ( get_os_type() == 9 ) {
            start_terminal_session_current_directory();
        }

    } else if ( strcmp( cmd, "hist" ) == 0 ) {
        const char* home_dir = getenv( "HOME" );
        if ( home_dir == NULL ) {
            fprintf( stderr, "%s Can't find HOME user path\n", FLAG_ERR );
            return 1;
        }

        char filepath[1024];
        snprintf( filepath, sizeof( filepath ), "%s/.zsh_history", home_dir );

        FILE* file = fopen( filepath, "r" );
        if ( file == NULL ) {
            fprintf( stderr, "%s Can't find .zsh_history file", FLAG_ERR );
            return 1;
        }
        fclose( file );

        printf( "Your command history: \n" );
        print_file_contents( filepath );

    } else if ( strcmp( cmd, "cache" ) == 0 ) {
        // Linux clears history only. macOS also clears saved Zsh sessions.
        if ( get_os_type() == 8 ) {
            const char* homeDir = getenv( "HOME" );
            if ( homeDir == NULL ) {
                fprintf( stderr, "%s Can't find HOME user path\n", FLAG_ERR );
                return 1;
            }

            struct stat statbuf;
            char zshHistoryPath[1024];
            snprintf( zshHistoryPath, sizeof( zshHistoryPath ), "%s/.zsh_history", homeDir );

            long zshHistorySize = 0;
            if ( stat( zshHistoryPath, &statbuf ) != -1 ) {
                zshHistorySize = statbuf.st_size;
            }

            long totalCacheSize = zshHistorySize;
            printf( "%s Cache size (/zsh_history): %ld bytes\n", FLAG_WARN, totalCacheSize );

            printf( "%s Clean cache? (y/n): ", FLAG_INFO );
            char response;
            scanf( " %c", &response );

            if ( response == 'y' || response == 'Y' ) {
                clear_zsh_history( homeDir );
                printf( "%s Cache cleaned\n", FLAG_OK );
            } else {
                printf( "Clean cancelled\n" );
            }
        } else {
            const char* homeDir = getenv( "HOME" );
            if ( homeDir == NULL ) {
                fprintf( stderr, "%s Can't find HOME user path\n", FLAG_ERR );
                return 1;
            }

            char sessionsDir[1024];
            snprintf( sessionsDir, sizeof( sessionsDir ), "%s/.zsh_sessions", homeDir );

            struct stat statbuf;
            if ( stat( sessionsDir, &statbuf ) == -1 || !S_ISDIR( statbuf.st_mode )) {
                fprintf( stderr, "%s Can't find .zsh_sessions folder\n", FLAG_ERR );
                return 1;
            }

            long dirSize = calculate_directory_size( sessionsDir );
            if ( dirSize == -1 ) {
                fprintf( stderr, "%s Can't calculate size of .zsh_sessions\n", FLAG_ERR );
                return 1;
            }

            char zshHistoryPath[1024];
            snprintf( zshHistoryPath, sizeof( zshHistoryPath ), "%s/.zsh_history", homeDir );

            long zshHistorySize = 0;
            if ( stat( zshHistoryPath, &statbuf ) != -1 ) {
                zshHistorySize = statbuf.st_size;
            }

            long totalCacheSize = dirSize + zshHistorySize;
            printf( "%s Cache size: %ld bytes\n", FLAG_WARN, totalCacheSize );

            printf( "%s Clean cache? (y/n): ", FLAG_INFO );
            char response;
            scanf( " %c", &response );

            if ( response == 'y' || response == 'Y' ) {
                clear_directory( sessionsDir );
                clear_zsh_history( homeDir );
                printf( "%s Cache cleaned\n", FLAG_OK );
            } else {
                printf( "Clean cancelled\n" );
            }
        }

    } else if ( strcmp( cmd, "help" ) == 0 ) {
        if ( get_os_type() == 9 ) {
            fprintf( stderr, "%s Lupi Zsh Addons v1.2.1\nUse:\n"
                "  Default tools:\n"
                "   help / -h - the command list\n"
                "   version / -v - show version and repository\n"
                "   cache - the terminal cache size and clean it\n"
                "   new - start new terminal session\n"
                "   newc - start new terminal session in current directory\n"
                "   space - show disk usage of home directory\n"
                "\n"
                "  Environment tools:\n"
                "   hist - the command history of your terminal\n"
                "   Usage: rc [option] - show or edit .zshrc\n"
                "     Options:\n"
                "      view - show .zshrc contents\n"
                "      edit - edit .zshrc using nano\n"
                "   Usage: script / -s [option] [script name]\n"
                "     Options:\n"
                "      edit   / ed [script name] - edit your script using nano\n"
                "      rename / rn [old script name] [new script name] - rename your script\n"
                "      remove / rm [script name] - remove your script\n"
                "      list   / ls - return a list of your scripts\n"
                "      create / ca [script name] [.sh file path] - create or copy a script\n"
                "     Repository: https://github.com/0netervezer0/Lupi-Zsh-Addons\n", FLAG_WARN );
        } else {
            fprintf( stderr, "%s Lupi Zsh Addons v1.2.1\nUse:\n"
                "  Default tools:\n"
                "   help / -h - the command list\n"
                "   version / -v - show version and repository\n"
                "   cache - the terminal cache size and clean it\n"
                "   space - show disk usage of home directory\n"
                "\n"
                "  Environment tools:\n"
                "   hist - the command history of your terminal\n"
                "   Usage: rc [option] - show or edit .zshrc\n"
                "     Options:\n"
                "      view - show .zshrc contents\n"
                "      edit - edit .zshrc using nano\n"
                "   Usage: script / -s [option] [script name]\n"
                "     Options:\n"
                "      edit   / ed [script name] - edit your script using nano\n"
                "      rename / rn [old script name] [new script name] - rename your script\n"
                "      remove / rm [script name] - remove your script\n"
                "      list   / ls - return a list of your scripts\n"
                "      create / ca [script name] [.sh file path] - create or copy a script\n"
                "     Repository: https://github.com/0netervezer0/Lupi-Zsh-Addons\n", FLAG_WARN );
        }

    } else if ( strcmp( cmd, "version" ) == 0 ) {
        printf( "%s Lupi Zsh Addons v1.2.1\n", FLAG_OK );
        printf( "Repository: https://github.com/0netervezer0/Lupi-Zsh-Addons\n" );

    } else {
        // Built-in commands take precedence over scripts with the same name.
        const char* homeDir = getenv( "HOME" );
        if ( homeDir ) {
            char scriptPath[1024];
            snprintf( scriptPath, sizeof( scriptPath ), "%s/my scripts/%s.sh", homeDir, cmd );

            if ( access( scriptPath, F_OK ) == 0 ) {
                int scriptArgCount = argc - 2;
                int exitCode = execute_script_with_arguments( scriptPath, scriptArgCount, &argv[2] );
                return exitCode == 0 ? 0 : 1;
            }
        }

        fprintf( stderr, "%s Unknown argument '%s'. Use 'help' to see the command list\n", FLAG_ERR, cmd );
        return 1;
    }

    return 0;
}
