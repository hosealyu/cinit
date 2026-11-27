# Contributing

This guide describes how to extend Cinit with additional build systems or compilers.

## Project layout

```text
build-systems.conf       Build-system registry
compilers.conf           Compiler registry
templates/common/        Files copied for every generated project
templates/<id>/          Build-system-specific files
templates/manual/        Direct-compiler instructions
```

The files in `templates/common/` are copied for every selection. Template filenames become generated filenames. Cinit replaces these placeholders in template files:

- `@EXECUTABLE_NAME@` - generated executable name
- `@PROJECT_NAME@` - generated project name
- `@COMPILER_NAME@` - detected compiler executable

## Add a build system

Add one tab-separated row to `build-systems.conf`:

```text
id<TAB>display name<TAB>command candidates separated by |
```

For example:

```text
make	Make	make
bazel	Bazel	bazel|bazelisk
```

Requirements:

- Use a unique ID.
- Provide a user-facing display name.
- List one or more executable candidates in detection order.
- Create `templates/<id>/` with the build configuration and a `README.md`.
- Include build, run, and test instructions in the generated README.

Cinit detects the first available executable candidate and uses the template directory matching the registry ID.

## Add a compiler

Add one tab-separated row to `compilers.conf` using the same format:

```text
id<TAB>display name<TAB>command candidates separated by |
```

For example:

```text
gcc	GNU C Compiler	gcc
```

Compiler selections use `templates/manual/README.md`; Cinit replaces `@COMPILER_NAME@` with the detected executable and `@EXECUTABLE_NAME@` with the generated executable name.

## Validate an addition

Run the smoke test:

```sh
bash tests/smoke.sh
```

For a build system, also verify that its generated project builds and runs the application and passes `tests/test_hello.c`. For a compiler, verify both direct compilation commands in the generated README.
