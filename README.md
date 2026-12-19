# Lupi Zsh Addons

Lupi is a command-line tool for inspecting Zsh history, editing `~/.zshrc`, checking disk space and running personal Bash scripts by name.

[macOS commands](docs/commands_macos.md) · [Linux commands](docs/commands_linux.md) · [Managing scripts](#managing-scripts)

## Install or update

This guide covers **v1.2.1**. The macOS binary is built for Apple Silicon. The bundled Linux binary is still **v1.1**. Build from source on Linux or Intel Macs to use the commands below.

Clone the repository once. For updates, run `git pull --ff-only` from your existing checkout instead.

```sh
git clone https://github.com/0netervezer0/Lupi-Zsh-Addons.git
cd Lupi-Zsh-Addons
```

### macOS on Apple Silicon

```sh
sudo install -d /usr/local/bin
sudo install -m 755 build/macos/lupi /usr/local/bin/lupi
```

### Build from source

On Linux or macOS, use a C compiler such as GCC or Clang. Run these commands from the repository root.

```sh
cc -O2 main/*.c -o lupi
./lupi --version
sudo install -d /usr/local/bin
sudo install -m 755 lupi /usr/local/bin/lupi
```

Make sure `/usr/local/bin` is on your `PATH`. Lupi uses `bash` to run scripts and `nano` to edit them.

```sh
lupi --version
lupi --help
```

## Managing scripts

Lupi stores scripts in `~/my scripts/` and adds the `.sh` extension. Use a short name such as `greet` without the extension. Avoid built-in commands and aliases, which take precedence over script names.

| Command | Short form | What it does |
| --- | --- | --- |
| `lupi script create <name>` | `lupi -s ca <name>` | Creates a template and opens it in nano. Fails if the name exists. |
| `lupi script create <name> <file.sh>` | `lupi -s ca <name> <file.sh>` | Copies the file and makes it executable. **Overwrites an existing script with that name.** |
| `lupi script edit <name>` | `lupi -s ed <name>` | Opens the script in nano, adding the template if the file is empty. |
| `lupi script rename <old> <new>` | `lupi -s rn <old> <new>` | Renames a script if the new name is available. |
| `lupi script remove <name>` | `lupi -s rm <name>` | Deletes the script without prompting. |
| `lupi script list` | `lupi -s ls` | Lists scripts in the storage directory. |
| `lupi <name> [args...]` | | Runs the script with Bash. |

The `script` subcommands return `0` on success and `1` on failure, including invalid usage and editor failures. Running a saved script also returns `1` if argument validation fails or Bash exits unsuccessfully.

## Passing arguments

Run `lupi script create greet` and add these lines below the template comments. Save the file and exit nano.

```bash
printf 'Hello, %s!\n' $arg0$
printf 'City: %s\n' $?arg1$
```

```sh
lupi greet "Ada Lovelace" London
# Hello, Ada Lovelace!
# City: London

lupi greet Ada
# Hello, Ada!
# City:
```

- Positions start at zero. `$arg0$` requires the first argument. `$?arg1$` uses the second argument if supplied.
- Write placeholders as separate, unquoted words. Lupi quotes each supplied value before running Bash and removes omitted optional placeholders. Quote values containing spaces **when calling** `lupi`.
- The highest required index plus one sets the minimum argument count. The highest index of either kind plus one sets the maximum. Repeating a placeholder reuses the same value.
- Lupi skips lines whose first non-whitespace character is `#`. It expands placeholders in a temporary copy, leaving the saved script unchanged.

## Test script exit codes

From the repository root, run `sh tests/script_exit_codes.sh`. The test compiles a temporary binary and uses an isolated home directory and a stand-in for nano.
