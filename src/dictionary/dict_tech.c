#include "dictionary.h"
#include <string.h>

static const char *const tech_words[] = {
  /* Common abbreviations */
  "amt", "api", "app", "args", "buf", "buffer", "cfg", "ch", "config",
  "ctx", "cur", "db", "env", "err", "id", "impl", "info", "init",
  "json", "len", "msg", "num", "obj", "ok", "param", "path", "pkg",
  "ref", "req", "res", "self", "src", "std", "str", "sys", "this",
  "tx", "txt", "url", "val",
  /* Python built-ins */
  "bool", "bytes", "chr", "dict", "dir", "divmod", "enumerate", "eval",
  "exec", "filter", "float", "format", "frozenset", "getattr", "globals",
  "hasattr", "hash", "help", "hex", "id", "input", "int", "isinstance",
  "issubclass", "iter", "len", "list", "locals", "map", "max", "memoryview",
  "min", "next", "object", "oct", "open", "ord", "pow", "print",
  "property", "range", "repr", "reversed", "round", "set", "setattr",
  "slice", "sorted", "staticmethod", "str", "sum", "super", "tuple",
  "type", "vars", "zip",
  /* Python common modules/methods */
  "append", "encode", "decode", "join", "split", "strip", "replace",
  "startswith", "endswith", "items", "keys", "values", "get", "pop",
  "update", "copy", "clear", "count", "index", "insert", "remove",
  "reverse", "sort", "read", "write", "close", "flush", "seek", "tell",
  /* JavaScript built-ins */
  "console", "require", "module", "exports", "undefined", "null",
  "parseInt", "parseFloat", "isNaN", "isFinite", "setTimeout",
  "setInterval", "clearTimeout", "clearInterval", "Promise", "async",
  "await", "yield", "Symbol", "Proxy", "Reflect", "Map", "Set",
  "WeakMap", "WeakSet", "Array", "Object", "String", "Number",
  "Boolean", "RegExp", "Date", "Error", "TypeError", "JSON",
  /* PHP built-ins */
  "array", "isset", "unset", "empty", "echo", "print", "die", "exit",
  "include", "require", "include_once", "require_once", "function",
  "class", "interface", "trait", "extends", "implements", "namespace",
  "use", "new", "clone", "instanceof", "try", "catch", "finally",
  "throw", "return", "yield", "match", "enum", "readonly"
};

bool
in_tech_dict (const char *word)
{
  int low = 0, high = sizeof (tech_words) / sizeof (tech_words[0]) - 1;
  while (low <= high)
    {
      int mid = low + (high - low) / 2;
      int cmp = strcmp (tech_words[mid], word);
      if (cmp == 0) return true;
      if (cmp < 0) low = mid + 1;
      else high = mid - 1;
    }
  return false;
}
