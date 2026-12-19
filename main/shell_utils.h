// Lupi Zsh Addons v1.2.1
// Shell, terminal and filesystem utilities

#ifndef SHELL_UTILS_H
#define SHELL_UTILS_H


// Platform codes used by the CLI: 9 = macOS, 8 = Linux, 0 = unsupported.
int get_os_type();

// ! "Default commands"
// * Functions for "cache" command
long calculate_directory_size( const char* path );
void clear_directory( const char* path );
void clear_zsh_history( const char* homeDir );

// * Functions for "new"/"newc" command
void start_terminal_session();
void start_terminal_session_current_directory();

// * Functions for "space" command
void show_disk_space();

// ! "Environment commands"
// * Function for "hist" command
void print_file_contents( const char* filepath );

// * Functions for "rc" command
void view_zshrc();
void edit_zshrc();

#endif
