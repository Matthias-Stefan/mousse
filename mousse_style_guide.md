# Mousse Style Guide

## File Header

Every file starts with this Doxygen block:

```cpp
/// @copyright Copyright (c) 2026 Mousse. All Rights Reserved.
/// @file mousse_log.hpp
/// @brief
/// @author Matthias Stefan
/// @version 0.1
/// @date 2026-11-25
```

- `@file`: file name, matching the actual file.
- `@brief`: one sentence describing the purpose of the file.
- `@date`: creation date, ISO format (`YYYY-MM-DD`).

Headers continue with `#pragma once` after the block.

## Includes

Include root is `src/`, project headers are included with their full path from there
(`"mousse/..."`), never relative (`"../render/window.hpp"`).

Order, one group per block, blank line between groups, alphabetical inside a group:

1. Own header (only in `.cpp` files, verifies that headers are self-contained)
2. C++ standard library (`<...>`)
3. Third-party libraries (`<...>`)
4. Project headers (`"mousse/..."`)

```cpp
// mousse_app.cpp
#include "mousse/mousse_app.hpp"

#include <expected>
#include <string>

#include <SDL3/SDL.h>

#include "mousse/mousse_log.hpp"
#include "mousse/renderer.hpp"
```

Rules:

- Angle brackets for std and third-party, quotes for project headers.
- Include what you use. Do not rely on transitive includes.
