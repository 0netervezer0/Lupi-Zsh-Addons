#ifndef SCRIPT_MANAGER_H
#define SCRIPT_MANAGER_H

// Script management commands return 0 on success and 1 on failure.
int script_create( const char* name, const char* scriptPath );
int script_create_empty( const char* name );
int script_edit( const char* name );
int script_rename( const char* oldName, const char* newName );
int script_remove( const char* name );
int script_list( void );
int execute_script_with_arguments( const char* scriptPath, int argCount, char* const args[] );


#endif
