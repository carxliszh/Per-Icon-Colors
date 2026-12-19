# Per-Icon Colors — Android prototype

This is an **experimental source project**, not a tested `.geode` binary yet.

## Intended behavior
- Adds an **Icon Colors** button to the Geometry Dash garage.
- Opens a color editor for the currently highlighted icon.
- Saves primary and secondary RGB colors separately for each `(icon type, icon ID)`.
- Applies those colors whenever Geometry Dash rebuilds that icon's `SimplePlayer`.
- Includes a reset button for the selected icon.

## Target
- Geometry Dash: 2.2091 (Android)
- Geode SDK: v6.1.0
- Build target: Android64 (suitable for a 64-bit Android device such as the Galaxy S24 FE)

## Build automatically with GitHub Actions
1. Create a new GitHub repository.
2. Upload the contents of this folder to the repository's `main` branch.
3. Open the repository's **Actions** tab and enable workflows if GitHub asks.
4. Run **Build Android mod**, or push a commit to `main`.
5. When the workflow finishes, open its run and download the `Per-Icon-Colors-Android64` artifact.
6. Extract the artifact and copy the `.geode` file to:
   `/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`
7. Restart Geometry Dash through the Geode launcher.

## Important testing notes
This prototype has not been compiled or tested against the exact Android build in this environment. The Geode SDK's class bindings can change between releases, and the garage button position may need adjustment for the phone's aspect ratio. If the build fails, the GitHub Actions log will show the exact compiler error to fix.

Do not install a `.geode` file unless the build workflow completed successfully.
