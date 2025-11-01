# Animation to Float Curve Converter for UE4

An Unreal Engine 4 editor plugin that extracts bone animation data from Animation Sequences and converts them into reusable Float Curve (UCurveVector) assets. This tool enables data-driven animation workflows by making bone transform data available as curve assets.

## What It Does

This plugin provides an editor window that converts skeletal bone animation data from UAnimSequence assets into UCurveVector curve assets. It extracts the location and/or rotation data of a specific bone across the animation timeline and saves it as standalone curve assets that can be used elsewhere in your project.

**Primary Use Cases:**
- Extract bone transform data for procedural animation systems
- Create reusable animation curves from existing animations
- Generate additive animation curves relative to a reference pose
- Convert animation data into a format usable by Blueprint or C++ systems
- Simplify and compress animation curves for performance optimization

## Installation

1. Clone or download this repository into your UE4 project's `Plugins` directory:
   ```
   YourProject/Plugins/LightweightAnimation/
   ```

2. Rebuild your project. UE4 will automatically compile the plugin on next launch.

3. The plugin will appear in the Plugins menu once enabled.

## How to Use

### Basic Workflow

1. **Select Animation Sequence(s)** in the Content Browser
   - Right-click on one or more UAnimSequence assets

2. **Open Converter Window**
   - In the context menu, navigate to the **Animation** section
   - Click **"Create Curves"**

3. **Configure Conversion Settings** (see Configuration Options below)
   - Choose which bone to extract (by index)
   - Select output type (Location, Rotation, or Both)
   - Configure frame spacing, interpolation, and other options

4. **Convert**
   - Click the **"Convert"** button
   - Select an output folder in the dialog that appears
   - The plugin will generate UCurveVector assets with your specified settings

5. **Result**
   - New curve assets will be created in your chosen folder
   - Assets are named automatically: `Curve_[AnimName]_[Location/Rotation]`
   - These curves can now be used in Blueprints, Materials, or C++ code

### Configuration Options

#### Source Settings
- **Index**: The bone index to extract animation data from (0-60 range in default UI)

#### Output Settings
- **Frame Spacing**:
  - `Raw`: Outputs curve keys using frame numbers (0, 1, 2, ...)
  - `Uniform`: Outputs curve keys in seconds (scaled by animation framerate)
  
- **Output Files**:
  - `Location`: Creates only location curves (X, Y, Z position)
  - `Rotation`: Creates only rotation curves (Euler angles)
  - `Both`: Creates both location and rotation curve assets

#### Naming Settings
- **Remove Prefix**: Option to strip a prefix from output asset names (default: "A_")
- **Remove Suffix**: Option to strip a suffix from output asset names

#### Interpolation Settings
- **Interpolation Mode**: Choose from Linear, Constant, Cubic, or None
- **Tangent Mode**: Configure tangent behavior for cubic interpolation
- **Tangent Weight Mode**: Set tangent weighting for cubic interpolation

#### Additive Settings
- **Additive**: Enable to create additive curves (relative to a reference frame)
- **Reference Frame**:
  - `First`: Use the first frame as reference
  - `Last`: Use the last frame as reference  
  - `Custom`: Use a specific frame index as reference

#### Compression Settings
- **Remove Redundant Keys**: Enable curve simplification to reduce key count
- **Tolerance**: Maximum error threshold for key removal (0.0-1.0)

## Project Structure

```
LightweightAnimation/
├── Source/LightweightAnimation/
│   ├── Public/
│   │   └── LightweightAnimation.h          - Module interface
│   └── Private/
│       ├── LightweightAnimation.cpp        - Module implementation & Content Browser integration
│       ├── LightweightAnimationStyle.h/cpp - UI styling
│       └── Dialogs/
│           ├── FolderSelector.h/cpp        - Output folder picker dialog
│           └── Convertor/
│               ├── Convertor.h/cpp         - Core conversion logic
│               ├── ConverterWindow.h/cpp   - Main UI window
│               └── ConvertorDetails.h/cpp  - Property customization
├── Resources/
│   └── Icon128.png                         - Plugin icon
└── LightweightAnimation.uplugin            - Plugin descriptor
```

## Technical Details

- **Module Type**: Runtime module (with editor functionality)
- **Target UE4 Version**: 4.24 and later
- **Content Browser Integration**: Adds context menu actions to UAnimSequence assets
- **Output Format**: UCurveVector assets (3-channel float curves)

The plugin registers a custom details panel for configuration and extends the Content Browser's asset context menu to provide quick access to the conversion functionality.

## Limitations

- Bone selection is currently index-based (0-60). Future versions may include skeleton-aware bone name selection.
- The plugin extracts raw animation track data; ensure your animations are properly baked before conversion.
- Complex skeletal hierarchies should be tested to verify correct bone indexing.
- Generated curves are independent of the source animation and won't update if the source changes.

## Roadmap

- [ ] Skeleton-aware bone selection with preview
- [ ] Bone name display instead of index-only selection
- [ ] Batch conversion with per-animation settings
- [ ] Preview curve data before conversion
- [ ] Support for scale transform extraction
- [ ] Additional output formats (CurveFloat, CurveLinearColor)
- [ ] Undo/redo support for curve operations

## Contributing

Contributions are welcome! Please see `CODE_OF_CONDUCT.md` for community guidelines and `docs/CODING_GUIDELINES.md` for development standards.

## License

This project is licensed under the MIT License. See `LICENSE` for full details.

## Useful References

- [Unreal Engine Animation System Overview](https://docs.unrealengine.com/4.27/en-US/AnimatingObjects/Skeletal/Overview/)
- [Unreal Engine Curves Documentation](https://docs.unrealengine.com/4.27/en-US/Basics/Assets/Curves/)
- [UE4 Plugin Development](https://docs.unrealengine.com/4.27/en-US/ProductionPipelines/Plugins/)
