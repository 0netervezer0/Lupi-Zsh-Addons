// Lupi Zsh Addons v1.2.1
// Shell, terminal and filesystem utilities

#include "shell_utils.h"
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

int get_os_type() {
    #ifdef __APPLE__
        return 9;
    #elif __linux__
        return 8;
    #else
        return 0;
    #endif
}

// Cache size and cleanup
long calculate_directory_size( const char* path ) {
    DIR* dir;
    struct dirent* entry;
    struct stat statbuf;
    long totalSize = 0;

    if (( dir = opendir( path )) == NULL ) {
        fprintf( stderr, "%s Can't find path", FLAG_ERR );
        return -1;
    }


    while (( entry = readdir( dir )) != NULL ) {
        if ( strcmp( entry -> d_name, "." ) == 0 || strcmp( entry -> d_name, ".." ) == 0 ) {
            continue;
        }

        char fullPath[1024];
        snprintf( fullPath, sizeof( fullPath ), "%s/%s", path, entry -> d_name );

        if ( stat( fullPath, &statbuf ) == -1 ) {
            fprintf( stderr, "%s Can't get file information", FLAG_ERR );
            continue;
        }

        if ( S_ISDIR( statbuf.st_mode )) {
            long dir_size = calculate_directory_size( fullPath );
            if ( dir_size == -1 ) {
                closedir( dir );
                return -1;
            }
            totalSize += dir_size;
        } else {
            totalSize += statbuf.st_size;
        }
    }

    closedir( dir );
    return totalSize;
}

// Remove nested directories but keep the top-level session directory.
void clear_directory( const char* path ) {
    DIR* dir;
    struct dirent* entry;
    struct stat statbuf;

    if (( dir = opendir( path )) == NULL ) {
        fprintf( stderr, "%s Can't open folder", FLAG_ERR );
        return;
    }

    while (( entry = readdir(dir)) != NULL ) {
        if ( strcmp( entry -> d_name, "." ) == 0 || strcmp( entry -> d_name, ".." ) == 0 ) {
            continue;
        }

        char fullPath[1024];
        snprintf( fullPath, sizeof( fullPath ), "%s/%s", path, entry -> d_name );

        if ( stat( fullPath, &statbuf ) == -1 ) {
            fprintf( stderr, "%s Can't get file include", FLAG_ERR );
            continue;
        }

        if ( S_ISDIR( statbuf.st_mode )) {
            clear_directory( fullPath );
            rmdir( fullPath ); 
        } else {
            if ( unlink( fullPath) == -1 ) {
                fprintf( stderr, "%s Can't delete files", FLAG_ERR );
            }
        }
    }
}

// Clear .zsh_history file
void clear_zsh_history( const char* homeDir ) {
    char path[1024];
    snprintf( path, sizeof( path ), "%s/.zsh_history", homeDir );

    FILE* file = fopen( path, "w" );
    if ( file != NULL ) {
        fclose( file );
    } else {
        fprintf( stderr, "%s Can't clear .zsh_history", FLAG_ERR );
    }
}

// macOS Terminal sessions
void start_terminal_session() {
    system( "open -a Terminal ~" );

    printf( "New session started\n" );
}

void start_terminal_session_current_directory() {
    char cwd[1024];

    if ( getcwd( cwd, sizeof( cwd )) == NULL ) {
        fprintf( stderr, "%s Can't get current directory", FLAG_ERR );
        return;
    }

    char command[2048];
    snprintf( command, sizeof( command ), "open -a Terminal \"%s\"", cwd );
    system( command );

    printf( "New session started in current directory\n" );
}

// Report usage for the filesystem containing the home directory.
void show_disk_space() {
    system( "df -h ~" );
}

void print_file_contents( const char* filepath ) {
    FILE* file = fopen( filepath, "r" );
    if ( file == NULL ) {
        fprintf( stderr, "%s Can't open file", FLAG_ERR );
        return;
    }

    char buffer[1024];
    while ( fgets( buffer, sizeof( buffer ), file ) != NULL ) {
        printf( "%s", buffer );
    }

    fclose( file );
}

// Zsh configuration
void view_zshrc() {
    const char* homeDir = getenv( "HOME" );
    if ( !homeDir ) {
        fprintf( stderr, "%s HOME not set\n", FLAG_ERR );
        return;
    }

    char path[1024];
    snprintf( path, sizeof( path ), "%s/.zshrc", homeDir );
    print_file_contents( path );
}

// Honor EDITOR when set and fall back to nano.
void edit_zshrc() {
    const char* editor = getenv( "EDITOR" );
    if ( !editor ) editor = "nano";
    const char* homeDir = getenv( "HOME" );
    if ( !homeDir ) {
        fprintf( stderr, "%s HOME not set\n", FLAG_ERR );
        return;
    }

    char cmd[2048];
    snprintf( cmd, sizeof( cmd ), "%s %s/.zshrc", editor, homeDir );
    system( cmd );
}
