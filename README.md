# Lupi Zsh Addons
## Simple addons for your zsh terminal

> ## Install or update on macOS

```bash
git clone https://github.com/0netervezer0/Lupi-Zsh-Addons
cd Lupi-Zsh-Addons/build/macos/
chmod u+x lupi
sudo mv lupi /usr/local/bin/
```
> ## Install or update on Linux

```bash
git clone https://github.com/0netervezer0/Lupi-Zsh-Addons
cd Lupi-Zsh-Addons/build/linux/
chmod u+x lupi
sudo mv lupi /usr/local/bin/
```
Ready! Now use it with command ```lupi```

You can delete Lupi-Zsh-Addons folder (repository folder) after installation.
> ### [Usage on macOS](docs/commands_macos.md)
> ### [Usage on Linux](docs/commands_linux.md)

## Build from source

From the repository root on macOS or Linux, run

```bash
cc main/*.c -o lupi
./lupi --help
```
