# Lightweight Animation Plugin for UE4

A streamlined Unreal Engine 4 plugin for efficient animation key creation and manipulation. Designed to reduce the overhead of standard animation workflows while maintaining compatibility with UE4's animation system.

## What It Does

This plugin provides tools to programmatically create animation sequences, set bone transforms, and convert animation data. It's built for developers who need to work with animations at the code level without the performance penalty of full-featured editors.

The plugin is currently in active development. It provides core functionality for key creation and transform management, with ongoing improvements to skeletal animation support.

## Installation

Clone or download this repository into your UE4 project's Plugins directory:

```
YourProject/Plugins/LightweightAnimation/
```

Rebuild your project. UE4 will compile the plugin automatically.

## Usage

The plugin provides C++ APIs for animation manipulation. Key functionality includes:

- Creating animation sequences programmatically.
- Setting bone transforms at specific time points.
- Converting animation data between formats.
- Dialog-based tools for animation workflows.

Refer to the source code in `Source/LightweightAnimation/Public/` for API documentation.

## Project Structure

- `Source/LightweightAnimation/` - Core plugin implementation.
- `Source/LightweightAnimation/Public/` - Public API headers.
- `Source/LightweightAnimation/Private/` - Implementation and editor dialogs.
- `docs/` - Project documentation and guidelines.
- `Resources/` - Plugin icon and visual assets.

## Limitations

This plugin is designed for runtime and editor use but is not a replacement for full animation editing suites. Complex skeletal rigs require testing and validation. The plugin currently targets UE4.24 and later.

## Roadmap

- Improved skeletal bone enumeration and validation.
- Enhanced animation data conversion utilities.
- Support for additional animation formats.
- Performance profiling and optimization.
- Extended documentation and example projects.

## Contributing

We welcome contributions. See `CODE_OF_CONDUCT.md` for community guidelines. Refer to `docs/CODING_GUIDELINES.md` for development standards.

## License

This project is licensed under the MIT License. See `LICENSE` for details.

## References

- Unreal Engine Documentation: https://docs.unrealengine.com/
- Animation System Overview: https://docs.unrealengine.com/4.27/en-US/AnimatingObjects/Skeletal/Overview/
