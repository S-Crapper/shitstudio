I'll create a comprehensive markdown file for you. Save this as `SHITSTUDIO_BUILD_GUIDE.md`:

```markdown
# Complete Guide: Building Shitstudio v1 on macOS (M1 Pro)

**Target Audience:** Students with M1 Pro MacBook Pros (16GB RAM)  
**Estimated Time:** 30-45 minutes for first build  
**macOS Version Required:** 11.0 (Big Sur) or later

---

## ⚠️ Important Notices

- **Shitstudio v1 on macOS is BETA QUALITY** - Expect some instability
- **v2 is under active development** - Use v1 branch for a working version
- **Build time:** ~10-15 minutes on M1 Pro
- **Disk space:** ~2GB needed for build

---

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Installing Dependencies](#installing-dependencies)
3. [Building Carla](#building-carla)
4. [Environment Configuration](#environment-configuration)
5. [Building Shitstudio](#building-shitstudio)
6. [Running Shitstudio](#running-shitstudio)
7. [Rebuilding After Changes](#rebuilding-after-changes)
8. [Creating Installers](#creating-installers)
9. [Troubleshooting](#troubleshooting)
10. [Uninstalling](#uninstalling)
11. [Additional Resources](#additional-resources)

---

## Prerequisites

### Required Tools

1. **Xcode Command Line Tools** (if not already installed):
   ```bash
   xcode-select --install
   ```

2. **Homebrew** (macOS package manager):
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

3. **Git** (should be included with Command Line Tools):
   ```bash
   git --version
   ```

---

## Installing Dependencies

### Step 1: Install All Required Packages

Copy and paste this entire command:

```bash
brew install meson ninja pkg-config gtk4 libadwaita gtksourceview5 \
             libsndfile libsamplerate fftw rubberband sdl2 rtmidi rtaudio \
             chromaprint boost guile lilv lv2 suil portaudio jack portmidi \
             yaml-cpp reproc vamp-plugin-sdk help2man cmake soxr yyjson \
             python3 pyqt5 libyaml
```

**Time:** ~5-10 minutes depending on internet speed

**What these are:**
- `meson`, `ninja`, `cmake` - Build systems
- `gtk4`, `libadwaita` - User interface libraries
- `libsndfile`, `libsamplerate`, `soxr` - Audio file handling
- `fftw`, `rubberband` - Audio processing
- `lv2`, `lilv`, `suil` - Plugin support
- `guile` - Scripting support
- Everything else - Various dependencies

---

## Building Carla

Carla is a **required dependency** for Shitstudio v1 (cannot be disabled). The Homebrew version is too old (2.5.10), so we need to build version 2.6.0 from source.

### Step 1: Clone Carla Repository

```bash
cd ~/Downloads
git clone https://github.com/falkTX/Carla.git
cd Carla
```

### Step 2: Checkout Version 2.6.0

```bash
git checkout v2.6.0
```

### Step 3: Build Carla

```bash
make
```

**Time:** ~3-5 minutes

### Step 4: Install Carla

```bash
sudo make install PREFIX=/usr/local
```

You'll be prompted for your password.

### Step 5: Verify Installation

```bash
ls -la /usr/local/lib/carla/libcarla_host-plugin.dylib
```

You should see the file listed. If not, the installation failed.

---

## Environment Configuration

These environment variables are **essential** for the build to work. You need to add them to your shell configuration file.

### Step 1: Open Your Shell Configuration

```bash
nano ~/.zshrc
```

### Step 2: Add Environment Variables

Scroll to the bottom of the file and paste these lines:

```bash
# Shitstudio Build Environment
export GUILE_LOAD_PATH="/opt/homebrew/share/guile/site/3.0"
export GUILE_LOAD_COMPILED_PATH="/opt/homebrew/lib/guile/3.0/site-ccache"
export GUILE_SYSTEM_EXTENSIONS_PATH="/opt/homebrew/lib/guile/3.0/extensions"
export LIBRARY_PATH="/opt/homebrew/lib:$LIBRARY_PATH"
export LDFLAGS="-L/opt/homebrew/lib"
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"
export DYLD_LIBRARY_PATH="/usr/local/lib/carla:$DYLD_LIBRARY_PATH"
```

### Step 3: Save and Exit

- Press `Ctrl + X`
- Press `Y` to confirm
- Press `Enter` to save

### Step 4: Reload Configuration

```bash
source ~/.zshrc
```

### Step 5: Verify Environment Variables

```bash
echo $LIBRARY_PATH
```

You should see `/opt/homebrew/lib:...` in the output.

---

## Building Shitstudio

### Step 1: Create Working Directory

```bash
cd ~/Downloads
mkdir -p OP
cd OP
```

### Step 2: Clone Shitstudio Repository

```bash
git clone https://github.com/shitstudio/shitstudio.git operator-1
cd operator-1
```

**Note:** We're naming it `operator-1` but you can use any name you want.

### Step 3: Checkout v1 Branch

**This is critical** - the master branch is v2 which is unstable:

```bash
git checkout v1
```

Verify you're on the right branch:

```bash
git branch
```

You should see `* v1`

### Step 4: Initialize Submodules

```bash
git submodule update --init --recursive
```

### Step 5: Configure the Build

```bash
meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled
```

**Build Options Explained:**
- `--prefix=/usr/local` - Where to install files
- `-Dbuildtype=release` - Optimized build (use `debug` for development)
- `-Duser_manual=false` - Skip building documentation
- `-Dtests=false` - Skip test suite
- `-Dmanpage=false` - Skip man page generation
- `-Djack=disabled` - Disable JACK audio (use CoreAudio instead)
- `-Dx11=disabled` - Disable X11 (macOS uses native windowing)

**Expected output:** Meson will check for all dependencies and configure the build. This should complete without errors.

### Step 6: Compile

```bash
meson compile -C build
```

**Time:** ~10-15 minutes

**Expected output:** You'll see lots of compilation messages and warnings (warnings are normal). It should end with something like:

```
[510/510] Linking target src/operator
```

**Common warnings you can ignore:**
- `'sprintf' is deprecated`
- `'gtk_tree_view_get_selection' is deprecated`
- `'adw_message_dialog_new' is deprecated`

### Step 7: Install (Optional but Recommended)

```bash
sudo meson install -C build
```

This installs Shitstudio system-wide.

### Step 8: Install GSettings Schema

**This step is required** for Shitstudio to find its configuration:

```bash
# Copy schema to Homebrew's glib location
sudo cp /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml \
        /opt/homebrew/share/glib-2.0/schemas/

# Compile the schemas
sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/
```

---

## Running Shitstudio

### Option 1: Run from Build Directory

```bash
cd ~/Downloads/OP/operator-1
./build/src/operator
```

### Option 2: Run Installed Version

If you ran `sudo meson install`:

```bash
/usr/local/bin/shitstudio
```

Or simply:

```bash
shitstudio
```

(if `/usr/local/bin` is in your PATH)

### First Launch

On first launch:
1. You may see a dialog asking to configure audio settings
2. Select **RtAudio** or **CoreAudio** as your audio backend (NOT Dummy)
3. Select your audio device (usually "Built-in Output")

---

## Rebuilding After Changes

### Quick Rebuild (Minor Changes)

If you only changed source code:

```bash
cd ~/Downloads/OP/operator-1
meson compile -C build
./build/src/operator
```

### Full Rebuild (Major Changes or Build Issues)

```bash
cd ~/Downloads/OP/operator-1

# Remove build directory
rm -rf build

# Reconfigure
meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled

# Compile
meson compile -C build

# Reinstall (if you made changes that affect installed files)
sudo meson install -C build

# Update schemas (only if you changed .gschema.xml files)
sudo cp /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml \
        /opt/homebrew/share/glib-2.0/schemas/
sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/
```

### Debug Build (For Development)

```bash
cd ~/Downloads/OP/operator-1
rm -rf build

meson setup build --prefix=/usr/local \
      -Dbuildtype=debug \
      -Doptimization=0 \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled

meson compile -C build
./build/src/operator
```

Debug builds are slower but provide better error messages and debugging information.

---

## Creating Installers

There are several ways to distribute your built application to others.

### Method 1: Simple ZIP (Quick & Easy)

**Best for:** Internal class distribution where everyone has Homebrew dependencies installed

#### Create the Script

Save this as `create_simple_installer.sh`:

```bash
#!/bin/bash

cd ~/Downloads/OP/operator-1

echo "🔨 Creating simple installer..."

# Create basic app bundle
mkdir -p Operator.app/Contents/MacOS
cp build/src/operator Operator.app/Contents/MacOS/
chmod +x Operator.app/Contents/MacOS/operator

# Create Info.plist
cat > Operator.app/Contents/Info.plist << 'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleExecutable</key>
    <string>operator</string>
    <key>CFBundleName</key>
    <string>Operator</string>
    <key>CFBundleIdentifier</key>
    <string>org.shitstudio.operator</string>
    <key>CFBundleVersion</key>
    <string>1.0.0</string>
    <key>LSMinimumSystemVersion</key>
    <string>11.0</string>
</dict>
</plist>
EOF

# Create ZIP
zip -r Operator.zip Operator.app

echo "✅ Created: Operator.zip"
echo ""
echo "⚠️  Note: Users need Homebrew dependencies installed to run this."
```

#### Run the Script

```bash
chmod +x create_simple_installer.sh
./create_simple_installer.sh
```

**To share:** Send `Operator.zip` to others. They unzip and drag to Applications.

**⚠️ Important:** Recipients must have:
- Homebrew installed
- All dependencies installed (the brew install command from earlier)
- Environment variables configured

---

### Method 2: DMG with Bundled Dependencies (Professional)

**Best for:** Distribution to users without development tools

This is more complex but creates a standalone installer.

#### Create the Script

Save this as `create_dmg_installer.sh`:

```bash
#!/bin/bash

set -e

APP_NAME="Operator"
VERSION="1.0.0"
BUNDLE="${APP_NAME}.app"

echo "Creating ${APP_NAME} installer..."

# Clean previous
rm -rf "$BUNDLE" *.dmg

# Create bundle structure
mkdir -p "$BUNDLE/Contents/"{MacOS,Frameworks,Resources,share/glib-2.0/schemas}

# Copy executable
echo "📦 Copying executable..."
cp build/src/operator "$BUNDLE/Contents/MacOS/"
chmod +x "$BUNDLE/Contents/MacOS/operator"

# Function to copy a library and update its install name
copy_and_fix_lib() {
    local lib=$1
    local frameworks_dir="$BUNDLE/Contents/Frameworks"
    
    if [ ! -f "$lib" ]; then
        return
    fi
    
    local libname=$(basename "$lib")
    
    # Skip if already copied
    if [ -f "$frameworks_dir/$libname" ]; then
        return
    fi
    
    echo "  Copying $libname..."
    cp "$lib" "$frameworks_dir/"
    chmod u+w "$frameworks_dir/$libname"
    
    # Change install name
    install_name_tool -id "@rpath/$libname" "$frameworks_dir/$libname" 2>/dev/null || true
    
    # Get and copy dependencies recursively
    otool -L "$lib" | grep -E "(\/opt\/homebrew|\/usr\/local)" | awk '{print $1}' | while read dep; do
        if [ -f "$dep" ]; then
            copy_and_fix_lib "$dep"
            local depname=$(basename "$dep")
            install_name_tool -change "$dep" "@rpath/$depname" "$frameworks_dir/$libname" 2>/dev/null || true
        fi
    done
}

# Copy all dependencies
echo "📚 Bundling dependencies (this may take a while)..."
otool -L build/src/operator | grep -E "(\/opt\/homebrew|\/usr\/local)" | awk '{print $1}' | while read lib; do
    copy_and_fix_lib "$lib"
    libname=$(basename "$lib")
    install_name_tool -change "$lib" "@rpath/$libname" "$BUNDLE/Contents/MacOS/operator" 2>/dev/null || true
done

# Add rpath to executable
install_name_tool -add_rpath "@executable_path/../Frameworks" "$BUNDLE/Contents/MacOS/operator" 2>/dev/null || true

# Copy schemas
echo "📋 Copying schemas..."
cp /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml \
   "$BUNDLE/Contents/share/glib-2.0/schemas/"
glib-compile-schemas "$BUNDLE/Contents/share/glib-2.0/schemas/"

# Copy other data files if they exist
if [ -d /usr/local/share/shitstudio ]; then
    echo "📁 Copying data files..."
    cp -r /usr/local/share/shitstudio "$BUNDLE/Contents/share/" 2>/dev/null || true
fi

# Create launcher script
echo "🚀 Creating launcher..."
cat > "$BUNDLE/Contents/MacOS/operator-launcher" << 'LAUNCHER'
#!/bin/bash

DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
BUNDLE_DIR="$DIR/.."

# Set up environment
export DYLD_FALLBACK_LIBRARY_PATH="$BUNDLE_DIR/Frameworks:$DYLD_FALLBACK_LIBRARY_PATH"
export XDG_DATA_DIRS="$BUNDLE_DIR/share:$XDG_DATA_DIRS"
export GSETTINGS_SCHEMA_DIR="$BUNDLE_DIR/share/glib-2.0/schemas"

# Launch the actual executable
exec "$DIR/operator" "$@"
LAUNCHER

chmod +x "$BUNDLE/Contents/MacOS/operator-launcher"

# Create Info.plist
cat > "$BUNDLE/Contents/Info.plist" << 'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleExecutable</key>
    <string>operator-launcher</string>
    <key>CFBundleIdentifier</key>
    <string>org.shitstudio.operator</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>Operator</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>1.0.0</string>
    <key>CFBundleVersion</key>
    <string>1</string>
    <key>LSMinimumSystemVersion</key>
    <string>11.0</string>
    <key>NSHighResolutionCapable</key>
    <true/>
    <key>NSRequiresAquaSystemAppearance</key>
    <false/>
</dict>
</plist>
PLIST

# Create DMG
echo "💿 Creating DMG..."

# Check if create-dmg is available
if command -v create-dmg &> /dev/null; then
    create-dmg \
      --volname "${APP_NAME} ${VERSION}" \
      --window-size 800 400 \
      --icon-size 100 \
      --app-drop-link 600 185 \
      "${APP_NAME}-${VERSION}.dmg" \
      "$BUNDLE"
else
    # Fallback to simple DMG creation
    mkdir dmg_temp
    cp -r "$BUNDLE" dmg_temp/
    ln -s /Applications dmg_temp/Applications
    
    hdiutil create -volname "${APP_NAME} ${VERSION}" \
                   -srcfolder dmg_temp \
                   -ov -format UDZO \
                   "${APP_NAME}-${VERSION}.dmg"
    
    rm -rf dmg_temp
fi

echo ""
echo "✅ Done! Installer created: ${APP_NAME}-${VERSION}.dmg"
echo ""
echo "To install create-dmg for prettier DMGs:"
echo "  brew install create-dmg"
```

#### Run the Script

```bash
chmod +x create_dmg_installer.sh
./create_dmg_installer.sh
```

This creates `Operator-1.0.dmg` which can be shared with others.

---

### Method 3: Using Official Shitstudio Installer Scripts

**Best for:** Learning professional build practices

The Shitstudio project provides official installer scripts at:  
https://github.com/shitstudio/shitstudio-installer

#### Explore the Official Scripts

```bash
# Clone the installer repository
cd ~/Downloads
git clone https://github.com/shitstudio/shitstudio-installer.git
cd shitstudio-installer

# Install Node.js dependencies
npm install

# Read their documentation
cat README.md

# Explore their scripts
ls -la scripts/
```

**Note:** The official scripts include:
- Professional dependency bundling
- Code signing (requires Apple Developer account - $99/year)
- Notarization (required for distribution outside App Store)
- Automated builds for multiple platforms

For classroom use, you can study their approach but use the simpler methods above unless you have access to an Apple Developer account.

---

## Troubleshooting

### Issue: "Library not loaded: libcarla_host-plugin.dylib"

**Cause:** Environment variable not set

**Solution:**
```bash
export DYLD_LIBRARY_PATH="/usr/local/lib/carla:$DYLD_LIBRARY_PATH"
./build/src/operator
```

Make sure this is in your `~/.zshrc` file.

---

### Issue: "Settings schema 'org.shitstudio.Shitstudio.general' is not installed"

**Cause:** GSettings schema not installed or not compiled

**Solution:**
```bash
sudo cp /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml \
        /opt/homebrew/share/glib-2.0/schemas/
sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/
```

---

### Issue: "ld: library 'yaml' not found"

**Cause:** Environment variables not set before building

**Solution:**
```bash
# Make sure these are in your ~/.zshrc
export LIBRARY_PATH="/opt/homebrew/lib:$LIBRARY_PATH"
export LDFLAGS="-L/opt/homebrew/lib"
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"

# Reload shell configuration
source ~/.zshrc

# Clean and rebuild
cd ~/Downloads/OP/operator-1
rm -rf build

meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled

meson compile -C build
```

---

### Issue: Audio backend shows "Dummy"

**Cause:** Build was configured without audio backend support

**Solution:** Rebuild with audio support:
```bash
cd ~/Downloads/OP/operator-1
rm -rf build

meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled \
      -Drtaudio=enabled \
      -Dportaudio=enabled

meson compile -C build
```

---

### Issue: Plugins crash when loading

**Known Issue:** Shitstudio v1 on macOS has beta-quality plugin support

**Workarounds:**
1. Use only AU (Audio Units) plugins - most stable on macOS
2. Use the built-in Shitstudio plugins:
   - Triple Synth
   - Compressor
   - Peak Limiter
   - Various effects (Phaser, Flanger, etc.)
3. Build in debug mode for better error messages:
   ```bash
   cd ~/Downloads/OP/operator-1
   rm -rf build
   
   meson setup build --prefix=/usr/local \
         -Dbuildtype=debug \
         -Doptimization=0 \
         -Duser_manual=false \
         -Dtests=false \
         -Dmanpage=false \
         -Djack=disabled \
         -Dx11=disabled
   
   meson compile -C build
   ./build/src/operator
   ```
4. Check Console.app for crash logs:
   - Open Console.app (Applications → Utilities → Console)
   - Filter for "operator" or "shitstudio"
   - Try loading the plugin again
   - Review the crash report

---

### Issue: "command not found: meson" after restart

**Cause:** Homebrew's bin directory not in PATH

**Solution:**
```bash
echo 'export PATH="/opt/homebrew/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

---

### Issue: Build fails with "File CHANGELOG.md does not exist"

**Cause:** Not on proper v1 branch or corrupted checkout

**Solution:** Fresh clone
```bash
cd ~/Downloads/OP
rm -rf operator-1
git clone https://github.com/shitstudio/shitstudio.git operator-1
cd operator-1
git checkout v1
git submodule update --init --recursive
```

Verify you're on v1:
```bash
git branch
# Should show: * v1
```

---

### Issue: "File TRANSLATORS does not exist"

**Cause:** Incomplete or corrupted v1 branch checkout

**Solution:**
```bash
cd ~/Downloads/OP/operator-1

# Verify you're on v1 branch
git checkout v1

# Make sure all files are present
git status

# If files are missing, pull again
git pull origin v1
git submodule update --init --recursive
```

---

### Issue: Compilation warnings about deprecated functions

**Status:** These are normal and can be ignored

**Examples of safe warnings:**
- `'sprintf' is deprecated`
- `'gtk_tree_view_get_selection' is deprecated`
- `'adw_message_dialog_new' is deprecated`

These are warnings about code using older API functions. They do not prevent the build from completing.

---

### Issue: npm errors when trying to use shitstudio-installer

**Cause:** Running npm in wrong directory

**Solution:**
```bash
# npm install should be run in the shitstudio-installer directory, NOT operator-1
cd ~/Downloads/shitstudio-installer
npm install

# NOT here:
# cd ~/Downloads/OP/operator-1  ← Wrong directory!
```

---

### Issue: "dyld[...]: Library not loaded" for other libraries

**Cause:** Missing Homebrew libraries

**Solution:** Reinstall dependencies
```bash
brew install meson ninja pkg-config gtk4 libadwaita gtksourceview5 \
             libsndfile libsamplerate fftw rubberband sdl2 rtmidi rtaudio \
             chromaprint boost guile lilv lv2 suil portaudio jack portmidi \
             yaml-cpp reproc vamp-plugin-sdk help2man cmake soxr yyjson \
             python3 pyqt5 libyaml
```

---

### Issue: Carla build fails

**Solution:** Check dependencies
```bash
# Make sure these are installed
brew install python3 pyqt5

# Clean Carla build
cd ~/Downloads/Carla
make clean
make

# Reinstall
sudo make install PREFIX=/usr/local
```

---

## Uninstalling

### Remove Installed Shitstudio

```bash
# Remove installed files
sudo rm -f /usr/local/bin/shitstudio
sudo rm -f /usr/local/bin/operator
sudo rm -rf /usr/local/share/shitstudio
sudo rm -f /usr/local/lib/libshitstudio*.dylib

# Remove schemas
sudo rm -f /opt/homebrew/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml
sudo rm -f /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml
sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/
```

### Remove Source Code

```bash
# Remove Shitstudio source
rm -rf ~/Downloads/OP/operator-1

# Remove Carla source
rm -rf ~/Downloads/Carla

# Remove installer scripts
rm -rf ~/Downloads/shitstudio-installer
```

### Remove Carla

```bash
cd ~/Downloads/Carla
sudo make uninstall PREFIX=/usr/local
```

### Remove Dependencies (Optional)

**⚠️ Warning:** Only do this if you're sure no other applications need these packages

```bash
brew uninstall meson ninja pkg-config gtk4 libadwaita gtksourceview5 \
               libsndfile libsamplerate fftw rubberband sdl2 rtmidi rtaudio \
               chromaprint boost guile lilv lv2 suil portaudio jack portmidi \
               yaml-cpp reproc vamp-plugin-sdk help2man cmake soxr yyjson \
               python3 pyqt5 libyaml
```

### Clean Environment Variables

Edit your `~/.zshrc`:
```bash
nano ~/.zshrc
```

Remove these lines:
```bash
# Shitstudio Build Environment
export GUILE_LOAD_PATH="/opt/homebrew/share/guile/site/3.0"
export GUILE_LOAD_COMPILED_PATH="/opt/homebrew/lib/guile/3.0/site-ccache"
export GUILE_SYSTEM_EXTENSIONS_PATH="/opt/homebrew/lib/guile/3.0/extensions"
export LIBRARY_PATH="/opt/homebrew/lib:$LIBRARY_PATH"
export LDFLAGS="-L/opt/homebrew/lib"
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"
export DYLD_LIBRARY_PATH="/usr/local/lib/carla:$DYLD_LIBRARY_PATH"
```

Save and reload:
```bash
source ~/.zshrc
```

---

## Additional Resources

### Official Documentation
- **User Manual:** https://manual.shitstudio.org/
- **Developer Docs:** https://docs.shitstudio.org/

### Community Support
- **Issue Tracker:** https://gitlab.shitstudio.org/shitstudio/shitstudio/-/issues
- **Forum:** https://forum.shitstudio.org/
- **Discord:** https://discord.gg/ScHUMcNtPb
- **Matrix Chat:** https://matrix.to/#/#shitstudiodaw:matrix.org
- **IRC:** #shitstudio on Libera.Chat

### Development Resources
- **GitHub Mirror:** https://github.com/shitstudio/shitstudio
- **GitLab (Primary):** https://gitlab.shitstudio.org/shitstudio/shitstudio
- **Installer Scripts:** https://github.com/shitstudio/shitstudio-installer
- **Release Downloads:** https://www.shitstudio.org/releases

### Learning Resources
- **Contributing Guide:** https://gitlab.shitstudio.org/shitstudio/shitstudio/-/blob/master/CONTRIBUTING.md
- **Developer Documentation:** https://docs.shitstudio.org/
- **API Reference:** Generated from source code

---

## Quick Reference Commands

### Check Build Status
```bash
cd ~/Downloads/OP/operator-1

# Check current branch
git branch  # Should show "* v1"

# Show build configuration
meson configure build

# Check if dependencies are found
meson configure build | grep -E "(carla|gtk4|libadwaita)"
```

### Clean Everything and Start Over
```bash
cd ~/Downloads/OP/operator-1

# Remove build directory
rm -rf build

# Reconfigure
meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled

# Compile
meson compile -C build
```

### Run from Build Directory
```bash
cd ~/Downloads/OP/operator-1
./build/src/operator
```

### Check Installed Version
```bash
# If you installed system-wide
shitstudio --version

# Or
/usr/local/bin/shitstudio --version
```

### View Build Logs
```bash
cd ~/Downloads/OP/operator-1

# View full build log
cat build/meson-logs/meson-log.txt

# View recent errors
tail -100 build/meson-logs/meson-log.txt
```

### Check Linked Libraries
```bash
cd ~/Downloads/OP/operator-1

# See what libraries the executable depends on
otool -L build/src/operator

# Check for Carla specifically
otool -L build/src/operator | grep carla
```

---

## Summary Checklist

Before distributing to students, verify:

### Build Environment
- [ ] Xcode Command Line Tools installed
- [ ] Homebrew installed and working
- [ ] All dependencies installed without errors
- [ ] Environment variables added to `~/.zshrc`
- [ ] Shell configuration reloaded (`source ~/.zshrc`)

### Carla Build
- [ ] Carla repository cloned
- [ ] Version 2.6.0 checked out
- [ ] Carla compiled successfully
- [ ] Carla installed to `/usr/local`
- [ ] `libcarla_host-plugin.dylib` exists and is accessible

### Shitstudio Build
- [ ] Shitstudio repository cloned
- [ ] v1 branch checked out (verify with `git branch`)
- [ ] Submodules initialized
- [ ] Meson configure completes without errors
- [ ] Compile completes (warnings OK, errors are not)
- [ ] Executable created at `build/src/operator`

### Installation
- [ ] `sudo meson install` completed
- [ ] Schemas copied to `/opt/homebrew/share/glib-2.0/schemas/`
- [ ] Schemas compiled successfully

### Runtime
- [ ] Application launches without crashes
- [ ] Audio backend is NOT "Dummy" (should be RtAudio/CoreAudio)
- [ ] Built-in plugins load successfully
- [ ] Basic functionality works (create project, add track, etc.)

### Optional - Installer
- [ ] Installer script created and tested
- [ ] DMG/ZIP creates successfully
- [ ] Installer tested on another Mac (if possible)

---

## Common Student Questions

### Q: Do I need to rebuild every time I make a change?

**A:** It depends on what you changed:
- **Source code only:** Just run `meson compile -C build`
- **Build configuration:** Delete `build/` and reconfigure
- **Dependencies:** Reinstall with Homebrew and rebuild

### Q: Can I use a different directory name instead of "operator-1"?

**A:** Yes! You can name it anything:
```bash
git clone https://github.com/shitstudio/shitstudio.git my-awesome-daw
cd my-awesome-daw
# Continue with the same build steps
```

### Q: Why is it called "operator" instead of "shitstudio"?

**A:** The executable name comes from your directory name (`operator-1`). If you cloned to a directory named `shitstudio`, the executable would be called `shitstudio`.

### Q: Can I build on Intel Macs?

**A:** Yes, but:
- Use `/usr/local` instead of `/opt/homebrew` in paths
- Some performance optimizations are M1-specific
- Test on your specific hardware

### Q: How much disk space do I need?

**A:** Approximately:
- Dependencies: ~1GB
- Source code: ~200MB
- Build artifacts: ~500MB
- Total: ~2GB

### Q: Can I delete the source code after installing?

**A:** You can, but you won't be able to rebuild or make changes. Keep it if you plan to develop.

### Q: Why do I need Carla?

**A:** Shitstudio v1 uses Carla as a **required** plugin host. It cannot be disabled. v2 may have different requirements.

### Q: Will this work on macOS Sequoia / Sonoma / Ventura?

**A:** Yes, it should work on macOS 11.0 (Big Sur) and later, including:
- macOS 11 Big Sur
- macOS 12 Monterey  
- macOS 13 Ventura
- macOS 14 Sonoma
- macOS 15 Sequoia

### Q: How do I update to a newer version of Shitstudio?

**A:**
```bash
cd ~/Downloads/OP/operator-1
git pull origin v1
git submodule update --init --recursive
rm -rf build
# Then rebuild from scratch
```

---

## Tips for Teaching This Material

### Week 1: Environment Setup
- Have students install Homebrew and dependencies together
- Troubleshoot common issues as a group
- Verify everyone's environment variables are set correctly

### Week 2: Building
- Walk through the build process step-by-step
- Explain what each meson option does
- Show how to read build errors

### Week 3: Development Workflow
- Teach quick rebuilds vs full rebuilds
- Show how to use debug mode
- Introduce git workflows for tracking changes

### Week 4: Distribution
- Start with simple ZIP method
- Progress to DMG creation
- Discuss code signing (advanced topic)

### Suggested Class Activities
1. **Build Race:** See who can complete first successful build
2. **Troubleshooting Exercise:** Give everyone a different broken build to fix
3. **Installer Comparison:** Compare student-made installers vs official ones
4. **Plugin Development:** Use built Shitstudio to test student-created plugins

### Assessment Ideas
- ✓ Successful build completion
- ✓ Working installer creation
- ✓ Debugging a provided build issue
- ✓ Adding a simple feature and rebuilding
- ✓ Creating documentation for a new feature

---

## License & Legal

### Shitstudio License
Shitstudio is licensed under the **GNU Affero General Public License v3.0 (AGPL-3.0)**

This means:
- ✓ You can use it freely
- ✓ You can modify it
- ✓ You can distribute your modifications
- ✗ You must release your modifications under AGPL-3.0
- ✗ You must provide source code to users

**For educational use:** AGPL-3.0 is appropriate and encourages open collaboration.

**For commercial use:** Consult with a lawyer about AGPL-3.0 implications.

### Trademark Notice
"Shitstudio" is a trademark. If you create a derivative work:
- Don't use "Shitstudio" in your application name
- You can say "Based on Shitstudio" or "Fork of Shitstudio"
- See https://gitlab.shitstudio.org/shitstudio/shitstudio/-/blob/master/TRADEMARKS.md

### Dependencies
All Homebrew dependencies have their own licenses (mostly MIT, BSD, GPL, LGPL). Check individual packages for details.

---

## Changelog

### Version 1.0 (February 2026)
- Initial comprehensive guide
- Tested on M1 Pro MacBook Pro
- macOS 14.x Sonoma
- Shitstudio v1.0.0

---

## Contributing to This Guide

Found an error? Have a suggestion? Please:

1. Test your proposed change on a clean system
2. Document exact steps taken
3. Include error messages (if fixing an issue)
4. Note your macOS version and hardware

---

## Acknowledgments

- **Shitstudio Development Team** - For creating this amazing DAW
- **Alexandros Theodotou** - Primary Shitstudio developer
- **Homebrew Team** - For the package manager
- **Carla Team** - For the plugin host

---

**Good luck with your DAW development course!** 🎵🎹🎸

---

*Document Version: 1.0*  
*Last Updated: February 14, 2026*  
*Tested on: M1 Pro MacBook Pro, 16GB RAM, macOS 14.x+*  
*Shitstudio Version: v1.0.0 (v1 branch)*
```



meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled

meson compile -C build

sudo meson install -C build

sudo cp /usr/local/share/glib-2.0/schemls /usr/local/share/as/org.shitstudio.Shitstudio.gschema.xml \
        /opt/homebrew/share/glib-2.0/schemas/

sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/


cd ~/Downloads/OP/operator-1
./build/src/operator

/usr/local/bin/shitstudio



shitstudio

cp ~/Downloads/OP/shitstudio-1/data/css-themes/ ~/.local/share/shitstudio/themes/css
 cp -r ~/Downloads/OP/shitstudio-1/data/css-themes/ ~/usr/local/share/shitstudio/themes/css
 cp -r ~/Downloads/OP/shitstudio-1/data/icon-themes/shitstudio-dark ~/.local/share/icons/

# Copy the CSS theme
cp ~/Downloads/OP/shitstudio-1/build/data/css-themes/shitstudio-theme.css ~/.local/share/shitstudio/themes/css/


meson setup build --prefix=/usr/local -Dbuildtype=release  -Duser_manual=false  -Dtests=false  -Dmanpage=false  -Djack=disabled  -Dx11=disabled --wipe
meson compile -C build --wipe
sudo meson install -C build
cp -r ~/Downloads/OP/shitstudio-1/data/icon-themes/shitstudio-dark ~/.local/share/icons/
cp ~/Downloads/OP/shitstudio-1/build/data/css-themes/shitstudio-theme.css ~/.local/share/shitstudio/themes/css/
cp ~/Downloads/OP/shitstudio-1/data/css-themes/ ~/.local/share/shitstudio/themes/css
cp -r ~/Downloads/OP/shitstudio-1/data/css-themes/ ~/usr/local/share/shitstudio/themes/css
cp -r ~/Downloads/OP/shitstudio-1/data/icon-themes/shitstudio-dark ~/.local/share/icons/
cp ~/Downloads/OP/shitstudio-1/build/data/css-themes/shitstudio-theme.css ~/.local/share/shitstudio/themes/css/
/usr/local/bin/shitstudio

cp /Users/bigguy/Downloads/OP/shitstudio-1/build/data/css-themes/shitstudio-theme.css ~/.local/share/shitstudio/themes/css/






rm -rf ~/.local/share/shitstudio/
rm -rf ~/.config/shitstudio/

cd ~/Downloads/OP/shitstudio-1


rm -rf build


meson setup build --prefix=/usr/local \
      -Dbuildtype=release \
      -Duser_manual=false \
      -Dtests=false \
      -Dmanpage=false \
      -Djack=disabled \
      -Dx11=disabled


meson compile -C build


sudo meson install -C build

sudo cp /usr/local/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml \
        /opt/homebrew/share/glib-2.0/schemas/
sudo glib-compile-schemas /opt/homebrew/share/glib-2.0/schemas/

/usr/local/bin/shitstudio