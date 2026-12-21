# TKS — Tk Status Format v1

TKS is Tk's proposed native project-status format. In v0.9.6, a `.tks` file
contains valid Tk source code that returns project metadata through functions
and emits a deterministic status report. This makes the file a real Tk
program, not a JSON or Markdown document renamed with a new extension.

## Current v1 contract

- File extension: `.tks`
- Encoding: UTF-8 source text (the current bootstrap's source handling applies)
- Header: `#tk 0.9` and `#mode app`
- Status vocabulary: `done`, `active`, `foundation`, `legacy`, `planned`,
  `missing`, `blocked`
- Status IDs are stable in v1: 1 through 7 in the order above; 0 means unknown.
- Status records are exposed by named Tk functions.
- `project/status.tks` is the canonical project status report.

## Important implementation boundary

The v0.7.0 bootstrap can compile and execute `.tks` because it accepts Tk source
regardless of the filename extension. It does not yet parse a separate TKS
declarative grammar, load TKS as structured data, or write TKS files. The
current file is executable Tk source, not a standalone data serialization
format. A future Tk-written lexer, parser, string indexing and file API are
required before TKS can become a declarative data format.

## Compatibility

The v1 status IDs and state spellings must not be reassigned. New states require
new IDs. Readers must reject unknown state names rather than silently treating
them as completed.

