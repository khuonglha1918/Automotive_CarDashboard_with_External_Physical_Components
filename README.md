# [Cranes FPT] Infotainment Application

This project is developed for research and education purposes in the domain of embedded systems and automotive infotainment. It aims to demonstrate key design principles, architecture, and implementation techniques used in modern infotainment systems.

---

## 🎯 Project Objectives

- Explore infotainment UI/UX design
- Simulate media playback and basic HMI interaction
- Integrate modular components (Media, Navigation, Settings, etc.)
- Experiment with Qt/QML for embedded infotainment interfaces

---

## 🧩 Technologies Used

- **Qt 6 / QtQuick / QML** – for user interface and animations
- **C++** – for backend logic or integration
- **QMediaPlayer** – for audio playback simulation
- **Git** – version control and collaboration

---

## 🖥️ Target Design

- Modern, responsive infotainment layout
- Main modules:
  - Media Player (Play, Pause, Shuffle, Repeat)
  - Navigation Placeholder
  - System Settings
- Dark theme with smooth transitions
- Touch-friendly and scalable UI components
- For reference:
## 🎨 Target Design (Reference)

![Target Design](reference/Design/Target_Design.jpg)

---

## 📂 Project Structure

```bash
INFOTAINMENTAPP_RESEARCH/
├── 📂model/                 # 🔹 Model: Data structures, business logic
│   └── ...                 # e.g., TrackModel.qml, PlaylistData.cpp
├── 📂view/                  # 🔹 View: UI components and screens
│   └── ...                 # e.g., MediaScreen.qml, SettingsView.qml
├── 📂controller/            # 🔹 Controller: Connects logic and UI
│   └── ...                 # e.g., MediaController.cpp, NavigationController.cpp
│
├── 📂Tool/                  # 🔧 Utility tools or helpers
├── 📂services/              # 🔌 Backend services (e.g., media player, file I/O)
├── 📂resource/              # 🖼️ Icons, images, fonts, styles
├── 📂reference/             # 📁 Documentation and design references
│   └── 📂Design/
│       └── ...             # e.g., Target_Design.jpg
│
├── 📂build/                 # ⚙️ Build directory (optional, generated)
├── 🧾 main.cpp              # 🚀 Entry point (C++)
├── 🧾 Main.qml              # 🔸 Root QML view
├── 🧾 rsc.qrc               # 📦 Qt resource file
├── 🧾 README.md             # 📖 Project documentation
├── 🧾 .gitignore            # 🚫 Git ignored files
├── 🧾 CMakeLists.txt        # 🏗️ Build configuration
└── 🧾 CMakeLists.txt.user   # 🛠️ User-specific Qt Creator settings
```


## 📚 Research Scope
- This project is part of ongoing research at FPT Cranes Lab, focusing on:

    - HMI/UX best practices for in-vehicle infotainment systems

    - Media control workflows on embedded platforms

    - Modular Qt/C++ application structure in resource-constrained environments
## 📄 License
- This project is for academic and research purposes only and is not intended for commercial deployment.

## 🙋‍♂️ Maintainer
 - Ngo Quang Loc (LocNQ11)
     - Email: LocNQ11@fpt.edu.com
 - Ho Tuan Phat
     - Email: PhatHT23@fpt.edu.com
