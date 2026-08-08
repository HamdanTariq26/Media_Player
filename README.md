<div align="center">

# 🎬 Media Player

### A Custom Desktop Multimedia Player Built with C++ & Qt

<p>
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt">
  <img src="https://img.shields.io/badge/CMake-Build%20System-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake">
  <img src="https://img.shields.io/badge/Qt%20Multimedia-Enabled-41CD52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt Multimedia">
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" alt="MIT License">
</p>

<p>
  A feature-rich desktop media player developed from scratch using
  <b>C++</b> and the <b>Qt Framework</b>, combining multimedia playback
  with a customizable graphical interface.
</p>

</div>

---

## 📖 Overview

**Media Player** is a desktop multimedia application developed using **C++ and Qt 6**.

The application uses Qt's multimedia framework to provide audio and video playback while implementing the surrounding application logic, controls, playlist management, background customization, fullscreen behavior, and user preferences.

The project was built as a practical exploration of **C++ application development, Qt Widgets, event-driven programming, multimedia APIs, GUI design, and resource management**.

---

## ✨ Features

### 🎵 Audio & Video Playback

* Play and pause media
* Stop playback
* Video rendering through `QVideoWidget`
* Audio output through `QAudioOutput`
* Support for common audio and video formats
* Open media directly through a file dialog

Supported file types include:

```text
MP4   AVI   MKV   MOV   WMV   FLV
MP3   WAV   FLAC
```

---

### 🎛️ Playback Controls

* ▶️ Play / Pause
* ⏹️ Stop
* 🔊 Volume control
* 🔇 Mute / Unmute
* ⏪ Seek backward
* ⏩ Seek forward
* 🎚️ Interactive playback timeline
* ⏱️ Current and total playback time
* ⚡ Playback speed control

Available playback speeds:

```text
0.5x
1.0x
1.5x
2.0x
```

The playback timeline is synchronized with `QMediaPlayer`, allowing the user to seek through the media interactively.

---

## 📋 Playlist

The built-in playlist allows multiple audio and video files to be added to a floating playlist window.

### Playlist workflow

```text
Select Files
     │
     ▼
┌───────────────┐
│   Playlist    │
│               │
│  Video 01     │
│  Video 02     │
│  Audio 01     │
└───────┬───────┘
        │
        ▼
   Select Item
        │
        ▼
   Start Playback
```

Each playlist item stores its corresponding local file path, allowing the selected media to be loaded and played directly.

---

## 🎨 Customizable Backgrounds

One of the defining features of the application is its customizable background system.

The player includes a collection of built-in backgrounds and allows users to select their own background image.

### Background options

* 🖼️ Built-in background collection
* 📂 Custom JPG background selection
* 🔄 Return to default background
* 💾 Remember selected background
* 🖥️ Dynamic background scaling

The selected background is stored through the application's `UserData` component and restored when the application starts.

---

## 🖥️ Fullscreen Mode

The player supports fullscreen playback for a more immersive viewing experience.

### Keyboard shortcuts

|  Key  | Action                  |
| :---: | :---------------------- |
| `F11` | Enter / exit fullscreen |
| `ESC` | Exit fullscreen         |

When fullscreen mode is activated, unnecessary interface controls are hidden to provide a cleaner viewing experience.

---

## 🔒 Lock / Unlock

The application includes a simple **Lock Mode**.

When activated, interactive controls and menu actions are disabled while a dedicated unlock button remains available.

This can be useful when media is playing and accidental interaction with the controls needs to be prevented.

---

## 🖥️ System Tray Integration

The application integrates with the Windows system tray using Qt's `QSystemTrayIcon`.

On startup, the application displays a welcome notification and maintains a system-tray presence.

---

## 🏗️ Architecture

The application follows a component-based structure separating the main window, background management, and user data handling.

```mermaid
flowchart TD

    A["🖥️ MainWindow"] --> B["🎵 QMediaPlayer"]
    A --> C["🔊 QAudioOutput"]
    A --> D["🎬 QVideoWidget"]

    A --> E["📋 Playlist"]
    A --> F["🎨 Background System"]
    A --> G["💾 UserData"]

    B --> D
    B --> C

    F --> G
    E --> B
```

### Core Components

#### `MainWindow`

The main application controller.

Responsible for:

* UI interaction
* Media playback
* Playback controls
* Playlist interaction
* Background management
* Fullscreen behavior
* Lock/unlock functionality
* System tray notifications

The implementation uses `QMediaPlayer`, `QAudioOutput`, and `QVideoWidget` as the core multimedia components.

#### `Background`

Handles the application's background-selection interface and built-in background resources.

#### `UserData`

Provides a lightweight mechanism for storing and retrieving the user's selected background.

---

## 📁 Project Structure

```text
Media_Player/
│
├── 📂 backgrounds/
│   └── Built-in background images
│
├── 📂 thumbnails/
│   └── Background thumbnails
│
├── 📂 icon/
│   └── Application icons
│
├── 🎨 Backgrounds.qrc
├── 🎨 thumbnails.qrc
├── 🎨 Icon.qrc
│
├── 🖥️ main.cpp
│
├── 🖥️ mainwindow.cpp
├── 🖥️ mainwindow.h
├── 🎨 mainwindow.ui
│
├── 🎨 background.cpp
├── 🎨 background.h
├── 🎨 background.ui
│
├── 💾 userdata.cpp
├── 💾 userdata.h
│
├── ⚙️ CMakeLists.txt
├── 🪟 MediaPlayer.ico
├── 🪟 app_icon.rc
│
├── 📜 LICENSE
├── 📄 README.md
└── 🚫 .gitignore
```

The project is configured through CMake and uses Qt's automatic resource compilation for the `.qrc` resource files.

---

## 🛠️ Technology Stack

| Technology                | Purpose                            |
| :------------------------ | :--------------------------------- |
| **C++**                   | Application logic                  |
| **Qt 6**                  | GUI framework                      |
| **Qt Widgets**            | Desktop interface                  |
| **Qt Multimedia**         | Audio & video playback             |
| **Qt Multimedia Widgets** | Video rendering                    |
| **CMake**                 | Build system                       |
| **Qt Resource System**    | Images, icons & application assets |

The current CMake configuration requires Qt 6.5+ with `Core`, `Widgets`, `Multimedia`, and `MultimediaWidgets`.

---

## 🚀 Getting Started

### Prerequisites

Before building the project, make sure you have:

* **Qt 6.5 or later**
* **CMake 3.19 or later**
* A compatible **C++ compiler**
* **Qt Multimedia** components

### Clone the Repository

```bash
git clone https://github.com/HamdanTariq26/Media_Player.git
```

```bash
cd Media_Player
```

### Build with Qt Creator

1. Open **Qt Creator**.
2. Select **Open Project**.
3. Open `CMakeLists.txt`.
4. Select a compatible Qt kit.
5. Configure the project.
6. Build the project.
7. Run `MediaPlayer`.

### Build with CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

The project is configured as a Qt executable named `MediaPlayer`.

---

## 🎮 Controls

| Control | Function           |
| :------ | :----------------- |
| ▶️      | Play / Pause       |
| ⏹️      | Stop               |
| 🔊      | Volume             |
| 🔇      | Mute               |
| ⏪       | Seek backward      |
| ⏩       | Seek forward       |
| 🎚️     | Seek through media |
| ⚡       | Playback speed     |
| `F11`   | Fullscreen         |
| `ESC`   | Exit fullscreen    |

---

## 🖼️ Screenshots

### Main Interface

![Media Player](screenshots/main-window.png)

### Playlist

![Playlist](screenshots/Playlist.png)

### Background Selection

![Background Selection](screenshots/backgrounds.png)

---

## 🎯 Project Goals

This project was developed to gain practical experience with:

* C++ desktop application development
* Qt Widgets
* Qt Multimedia
* Event-driven programming
* GUI design
* Multimedia playback
* Resource management
* File dialogs and local media
* Custom application behavior
* CMake project configuration

Rather than relying on a ready-made media-player interface, the application logic and user experience were assembled around Qt's multimedia components.

---

## 🔮 Future Improvements

Potential future enhancements include:

* [ ] Audio waveform visualization
* [ ] Subtitle support
* [ ] Drag-and-drop media loading
* [ ] Persistent playlists
* [ ] Playlist reordering
* [ ] Recently played media
* [ ] Equalizer and audio effects
* [ ] Additional playback controls
* [ ] Improved media metadata display
* [ ] Cross-platform packaging

---

## 👨‍💻 Developer

**Hamdan Tariq**

Bachelor's in Artificial Intelligence

This project was developed as a practical C++ and Qt multimedia application, exploring desktop GUI development, multimedia APIs, and interactive software design.

---

## 📜 License

This project is licensed under the **MIT License**.

See the [`LICENSE`](LICENSE) file for more information.

---

<div align="center">

### 🎬 Built with C++ & Qt

**[⬆ Back to Top](#-media-player)**

</div>
