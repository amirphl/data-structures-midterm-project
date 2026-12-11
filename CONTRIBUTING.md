# Contributing

1. Create an issue describing a bug or proposed change before substantial work.
2. Create a branch from `master` and keep each pull request focused.
3. Follow the existing C++ style and preserve the command syntax unless the change requires otherwise.
4. Build and test your change:

   ```sh
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```

5. Add or update smoke tests for behavior changes and update the README when commands or setup change.
6. Run the optional `cppcheck` command from the README when it is installed.
7. Open a pull request explaining the change and its verification. CI must pass before merging.

Do not commit build directories, generated binaries, credentials, or personal IDE settings.
