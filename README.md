# Game Engine

This is a game engine I developed and implemented while studying at SMU Guildhall. The engine itself is compiled into a static library and integrated into the executable files of game projects developed using it. 

> For more details about this engine, please refer the [document](https://gaotianji.site/#tech-demos).

## Engine Architecture

<img width="100%" alt="Engine Architecture Diagram" src="https://github.com/user-attachments/assets/66ac8950-0d9a-4fa3-88c9-9076a9ced127" />

* **EventSystem:** Facilitates robust communication across systems via event subscription, unsubscription, and firing mechanisms.
* **Window:** Manages application window creation and handles OS-level window messages.
* **InputSystem:** Processes inputs from various devices, including keyboard, mouse, and Xbox controllers.
* **Renderer:** Features a custom DirectX 11 rendering pipeline.
* **AudioSystem:** Handles audio resource loading and playback, powered by the FMOD API.
* **DevelopmentConsole:** Provides an in-game terminal for executing runtime commands and logging diagnostic information.
* **MathToolkit:** A comprehensive math library supporting vectors, matrices, easing curves, and core 3D math operations.

## Build Instructions

> **Important Dependency Note (FMOD):**
> The engine's audio system relies on FMOD. Since FMOD is proprietary commercial middleware (and even the free tier prohibits redistribution), this repository does not include the FMOD SDK. 
> 
> **Action Required:** Before compiling, please download the FMOD Studio API and place the SDK into: `Engine/Code/ThirdParty/fmod/`

**Prerequisites:**
* Visual Studio 2022
* FMOD Studio API (C++ SDK)

**Compilation Steps:**
1. Ensure both the engine project and the game project are located in the same parent directory.
2. Open the game project solution using **Visual Studio 2022**.
3. Set the build configuration to **Release / x64**.
4. Build the solution.
5. Navigate to the `Run/` directory and launch the compiled executable.
