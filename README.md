# Miriway

## Introducing Miriway
Miriway is a generic Wayland compositor implementing a traditional floating
window management policy. It handles native Wayland extensions, supports legacy
X11 applications via Xwayland, and leverages the robust Mir display server 
library to bring dynamic workspaces, hybrid graphics, and remote desktop support
to your environment.

Miriway has been tested with shell components from several desktop environments 
and comes with some scripts to help set up a variety of example configurations.
(See the `example-configs` directory.) 

Miriway is highly configurable via the configuration files
(`miriway-shell.config` and `miriway-shell.settings` in `~/.config` and,
optionally, install the components of the corresponding desktop environments.

To get you up and running quickly, run `miriway.setup` at any time or simply edit 
the configuration files `~/.config`.

Note that these configurations are provided on a "best effort" basis as they 
rely on the corresponding components on the host OS and we cannot test 
everything everywhere. They are known to work on the latest Ubuntu LTS.

Detailed setup instructions, example scripts, and configuration guides are available in our
documentation:  https://github.com/Miriway/Miriway/

## Miriway internals

At the core of Miriway is `miriway-shell`, a Mir based Wayland compositor that provides:
* A "floating windows" window management policy;
* Support for Wayland (and via `Xwayland`) X11 applications;
* Dynamic workspaces;
* Additional Wayland support for "shell components" such as panels and docks; and,
* Configurable shortcuts for launching standard apps such as launcher and terminal emulator.

In addition to `miriway-shell`, Miriway has:

* A "terminal emulator finder" script `miriway-terminal`, that works with most terminal emulators;
* A launch script `miriway` to simplify starting Miriway;
* A default configuration file `miriway-shell.config`; and,
* A greeter configuration `miriway.desktop` so Miriway can be selected at login

## Pre-packaged Miriway

Miriway is available as a Snap, which provides a basic default configuration 
and also includes the example configuration scripts to help set up a variety
of options.

[![miriway](https://snapcraft.io/miriway/badge.svg)](https://snapcraft.io/miriway)

It is also available in a variety of distributions, notably Fedora.

[![Packaging status](https://repology.org/badge/vertical-allrepos/miriway.svg)](https://repology.org/project/miriway/versions)

## Building Miriway from source

Miriway can be built and installed from source (without packaging as a Snap).
The source is available from GitHub:

```plain
git clone https://github.com/Miriway/Miriway.git && cd Miriway
```

### Dependencies

Miriway uses the latest version of Mir available from the mir-team "release" PPA:

```plain
sudo apt-add-repository ppa:mir-team/release
```

Build dependencies:
```plain
sudo apt install libmiral-dev libglib2.0-dev
```

Additional runtime dependencies:
```plain
sudo apt install mir-graphics-drivers-desktop
```

The default install is minimal and provides a basic shell and a default 
`Ctrl-Alt-T` command that tries to find a terminal emulator (by using 
`miriway-terminal`). If you don't already have a terminal emulator 
installed, then `sudo apt install xfce4-terminal` is a simple option.

### Building and Installing

```plain
mkdir build
cd build
cmake ..
cmake --build .
```

Installing

```plain
sudo cmake --build . -- install
```

Now you can run with `miriway`, or select "Miriway" from the login screen.

## Community

* [GitHub Discussions](https://github.com/Miriway/Miriway/discussions)
* [Matrix chat room](https://matrix.to/#/#miriway:matrix.org)
