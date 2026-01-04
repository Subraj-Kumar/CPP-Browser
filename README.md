# C++ Mini Browser & Image Viewer

A learning-focused C++ project built to understand how content viewers work internally, including parsing, rendering, event handling, and extensible system design.

This project started as a minimal browser engine and was later extended with a local image viewer. Both components share the same window, event loop, and rendering pipeline.

---

## Features

### Mini Browser Engine
- Load and render local HTML files
- Custom HTML tokenizer
- DOM tree construction using stack-based parsing
- Recursive DOM traversal and text rendering
- Clickable links (`<a>`) with navigation history
- Keyboard-based back navigation

### Image Viewer Extension
- Load images from a local directory
- Supported formats:
  - PNG
  - JPG / JPEG
- Aspect-ratio–preserving scaling
- Centered rendering with dark background
- Keyboard navigation:
  - Right Arrow → Next image
  - Left Arrow → Previous image
- Clean separation using an `ImageViewer` module

---

## Project Goals

This project is intentionally minimal and focused on fundamentals rather than completeness.

The main objectives were to gain hands-on experience with:
- Parsing and tokenization
- Tree-based data structures (DOM)
- Rendering pipelines
- Event-driven programming
- Resource management in C++
- Designing extensible systems

This is not a full browser or a full media player.

---

## Architecture Overview
    Local File (HTML / Image)
    ↓
    Loader Module
    ↓
    Tokenizer (HTML only)
    ↓
    DOM Tree Builder
    ↓
    Renderer
    ↓
    SFML Window


The Image Viewer is implemented as a separate application mode, reusing the same window and event loop.

---
## Project Structure

    src/
    ├── file_loader/
    ├── tokenizer/
    ├── dom/
    ├── renderer/
    ├── image_loader/
    ├── image_viewer/
    └── main.cpp

    include/
    ├── file_loader/
    ├── tokenizer/
    ├── dom/
    ├── renderer/
    ├── image_loader/
    └── image_viewer/

    assets/
    ├── sample_pages/
    ├── images/
    └── fonts/
---

## Controls

### Browser Mode
- Mouse Click → Open link
- Backspace → Go back

### Image Viewer Mode
- I → Enter image viewer
- Left Arrow → Previous image
- Right Arrow → Next image
- Esc → Exit image viewer

---

## Tech Stack

- Language: C++17
- Graphics & Input: SFML
- Build System: CMake
- Platform: Local desktop application

---

## Limitations

- No CSS support
- No JavaScript execution
- Local files only
- No image editing, zoom, or rotation
- No video or audio playback

These limitations are intentional to keep the project focused and understandable.

---

## Learning Outcome

Through this project, I learned how:
- Browsers tokenize and parse HTML
- Tree structures are used to represent documents
- Rendering pipelines work at a basic level
- Input events drive application state
- A system can be extended cleanly without rewriting existing code

---

## Future Improvements

- Basic word wrapping for text
- Scroll support
- Lightweight styling (CSS-like)
- Image zoom and pan
- Video playback using a dedicated decoding library

---

## Why This Project?

To better understand systems programming concepts by building small but complete components rather than relying on black-box libraries.

---

## License

This project is for learning and experimentation purposes.
