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

## Documentation

Public functions are documented with `@brief`, `@param` and `@return`. Private
functions, static callbacks, listeners and members only get a `@brief`. Overrides
are not documented (an override inherits the documentation of the interface).

Order: `@brief`, `@param` (declaration order), `@return`. Omit `@param` if there
are no parameters and `@return` for `void`.

Style:

- Short technical English, one sentence each, ending with a period.
- No `e.g.`, `etc.` or filler words.
- Types are referenced with `@ref`, code values with `@c`.

`@brief`:

- Functions: verb in third person (`Creates a window.`).
- Types and members: noun phrase (`Registered mapping groups.`).

`@param`:

- Form `name_ is the @ref Type ...` (`name_ is the ...` for non-types).
- Say what it is, not how it is used.

`@return`:

- Form `<Result>, otherwise <failure>.`, success first.
- Failure is `an @ref Error`, `@c nullptr` or `@c false`.
- `std::expected<void, Error>` returns `Nothing, otherwise an @ref Error.`
- `bool` returns `@c true if <condition>, otherwise @c false.`

```cpp
/// @brief Creates a window.
/// @param create_info_ is the @ref WindowCreateInfo describing the window.
/// @return The window, otherwise an @ref Error.
[[nodiscard]] static std::expected<std::unique_ptr<Window>, Error>
create(const WindowCreateInfo& create_info_);

/// @brief Registered mapping groups.
HandlePool<InputMappingGroup> m_mapping_groups{};
```

### Rules

- Short technical English. No filler like "This function" or "is used to".
- `@brief`: one line, starts with a verb in third person ("Creates", "Returns"), ends with a period.
- `@param`: name with its trailing underscore, then a noun phrase. No sentence.
- `@return`: say what comes back. For `std::expected`, name the value and the error. Do not repeat the type.
- `@ref` links documented types, functions and enums (`@ref Window`).
- `@c` marks code: values, fields, macros (`@c nullptr`, `@c true`, `@c m_width`).

```cpp
/// @brief Checks if the window received a close request.
/// @return @c true if the window should close.
```

### Members

Members use a `@brief` block above the declaration, like functions. The brief is
a noun phrase or a state description, one line, ends with a period.

/// @brief Platform-owned shared memory global, not owned by the window.
wl_shm* m_shm = nullptr;

/// @brief @c true after the first acked configure.
b8 m_configured = false;
