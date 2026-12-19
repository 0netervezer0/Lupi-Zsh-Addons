# Lupi v1.2.1 on Linux

[Installation](../README.md#install-or-update) · [Script commands](../README.md#managing-scripts) · [Script arguments](../README.md#passing-arguments)

**Build from source for v1.2.1.** The binary in `build/linux/lupi` is v1.1 and uses `script delete` where v1.2.1 uses `script remove`.

## Terminal and Zsh

| Command | What it does |
| --- | --- |
| `lupi help`, `lupi -h`, `lupi --help` | Shows commands and aliases. |
| `lupi version`, `lupi -v`, `lupi --version` | Prints the version and repository URL. |
| `lupi space` | Runs `df -h ~` to show free and used space on the filesystem containing your home directory. |
| `lupi hist` | Prints the saved contents of `~/.zsh_history`. |
| `lupi rc view` | Prints `~/.zshrc`. |
| `lupi rc edit` | Opens `~/.zshrc` in `$EDITOR`, falling back to nano if unset. |
| `lupi cache` | Reports the size of saved Zsh data and asks whether to clear it. |

### What does `lupi cache` clear?

Lupi reports the size of `~/.zsh_history`. Confirming clears this file. The macOS commands `new` and `newc` are unavailable on Linux.

Enter `n` to keep your data. **Only enter `y` or `Y` if you want to delete it.** Lupi does not create a backup.

## Personal scripts

Use `lupi script create greet` to open a new template in nano. Add `echo Hello`, save and exit, then run `lupi greet`. List saved scripts with `lupi -s ls`.

See the [full command table](../README.md#managing-scripts) for importing, editing, renaming and removing scripts, or try the [example with required and optional arguments](../README.md#passing-arguments).
