# QTidyLibClassic

[![Unit Tests](https://github.com/MrEricSir/QTidyLibClassic/workflows/CI/badge.svg)](https://github.com/MrEricSir/QTidyLibClassic/actions)

Qt wrapper for TidyLib Classic from the HTML Tidy project.

Provides HTML-to-XHTML conversion, DOM tree access, configurable options, and
diagnostics behind a clean Qt API.

"Classic" refers to the pre-2010 era version of [HTML Tidy](https://www.w3.org/People/Raggett/tidy/). This project is not compatible with the newer [HTML5 version.](https://www.html-tidy.org/). Both projects are not longer actively maintained.

## Project Origins

Originally developed for the [Fang newsreader](https://github.com/MrEricSir/Fang) to factor out the TidyLib wrapper boilerplate.

## Quick Start

```cpp
#include "QTidyLibClassic.h"

// Convert a HTML string to well-formed XHTML
QString xhtml = QTidyLibClassic::toXhtml(htmlString);
```

## Features

- HTML-to-XHTML conversion via TidyLib Classic
- DOM tree access via QTidyNode and QTidyAttribute
- Automatic UTF-8/UTF-16 encoding conversion for QString
- Diagnostics: error/warning counts, accessibility warnings, HTML version detection
- Static convenience methods
- Unit tests
- qtidy application provides a Qt-based replacement for tidy

## API

### Core

| Method | Description |
|--------|-------------|
| `toXhtml(html)` | Static convenience: convert HTML to XHTML with defaults. |
| `process(html)` | Convert HTML using configured options. |
| `root()` / `html()` / `head()` / `body()` | DOM tree accessors (valid after process()). |

### Configuration

| Method | Description |
|--------|-------------|
| `setXhtmlOutput(bool)` | Enable/disable XHTML output (default: true). |
| `setForceOutput(bool)` | Force output even on errors (default: true). |
| `setIndent(bool)` | Enable/disable indentation (default: false). |
| `setBodyOnly(bool)` | Output body content only (default: false). |
| `setDropEmptyParagraphs(bool)` | Drop empty paragraphs (default: true). |
| `setMakeClean(bool)` | Replace presentational markup with CSS (default: false). |
| `setMakeBare(bool)` | Remove Microsoft cruft (default: false). |
| `setWrapLength(int)` | Set line wrap length, 0 for no wrapping. |
| `setHideComments(bool)` | Strip HTML comments (default: false). |
| `setWord2000(bool)` | Aggressive Word 2000 cleanup (default: false). |
| `setLogicalEmphasis(bool)` | Replace i/b with em/strong. |
| `setDoctypeMode(DoctypeMode)` | Set DOCTYPE handling mode. |
| `setCharEncoding(QString)` | Set input/output character encoding. |
| ... | See QTidyLibClassic.h for the full list of ~40 option setters. |

### Diagnostics

| Method | Description |
|--------|-------------|
| `errorOutput()` | Diagnostic text from last process() call. |
| `errorCount()` | Error count from last process() call. |
| `warningCount()` | Warning count from last process() call. |
| `hasErrors()` | Whether last process() call had errors. |
| `detectedHtmlVersion()` | HTML version detected (0, 2, 3, or 4). |
| `detectedXhtml()` | Whether input was XHTML. |
| `releaseDate()` | TidyLib version string. |

### DOM Tree (QTidyNode)

| Method | Description |
|--------|-------------|
| `parent()` / `firstChild()` / `next()` / `prev()` | Navigation. |
| `children()` | Convenience list of child nodes. |
| `type()` / `name()` / `tagId()` | Node interrogation. |
| `isText()` / `isElement()` / `isHeader()` | Type checks. |
| `isP()` / `isDiv()` / `isImg()` / ... | Tag-specific checks. |
| `attribute(name)` / `hasAttribute(name)` | Attribute access by name. |
| `firstAttribute()` / `attributes()` | Attribute iteration. |

### Attributes (QTidyAttribute)

| Method | Description |
|--------|-------------|
| `name()` / `value()` / `attrId()` | Basic info. |
| `next()` | Iterate to next attribute. |
| `isHref()` / `isSrc()` / `isClass()` / ... | Type checks. |

For full details see [the documentation](https://mrericsir.github.io/QTidyLibClassic/qtidylibclassic.html) as well as the source code for [qtidy](https://github.com/MrEricSir/QTidyLibClassic/tree/main/tools/qtidy/).

## How To Include

The simplest way to include this library is via a submodule. You can use
the original repo or a forked version if you would like to modify it.

### Git Submodule

In the root directory of your project:

```bash
git submodule add https://github.com/MrEricSir/QTidyLibClassic.git external/QTidyLibClassic
git add .gitmodules
git commit -m "Add QTidyLibClassic submodule"
```

Then in your `CMakeLists.txt`:

```cmake
add_subdirectory(external/QTidyLibClassic)

target_link_libraries(YourApp PRIVATE QTidyLibClassic)
```

### TidyLib Dependency

QTidyLibClassic depends on TidyLib Classic. When used as a submodule, the parent project should provide a `TidyLib` CMake target. A copy of the TidyLib sources can be found in `external/tidylib-classic/`. TidyLib is available under its own separate license.

## Building and Running the Tests

```bash
cmake -B build
cmake --build build
ctest --test-dir build
```

On macOS, the test suite includes comparison tests that validate `qtidy` output
against the system `/usr/bin/tidy` binary across a variety of options and HTML inputs.

## Documentation

QDoc documentation can be generated with:

```bash
cmake --build build --target QTidyLibClassic_docs
```

The HTML output will be written to `build/docs/`.

## Logging

QTidyLibClassic uses the Qt logging category `qtidylibclassic`. Enable it with:

```
QT_LOGGING_RULES="qtidylibclassic.info=true"
```

## Contributing

Found a bug? Want to propose an improvement? File
[a ticket](https://github.com/MrEricSir/QTidyLibClassic/issues) and/or submit
[a pull request](https://github.com/MrEricSir/QTidyLibClassic/pulls).

Contributions are welcome!
