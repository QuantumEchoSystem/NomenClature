#include "dictionary.h"
#include <string.h>

static const char *const tech_words[] = {
  "Array", "Boolean", "Date", "Error", "JSON", "Map", "Number", "Object", "Promise", "Proxy",
  "Reflect", "RegExp", "Set", "String", "Symbol", "TypeError", "WeakMap", "WeakSet", "abs", "amt",
  "api", "app", "append", "args", "argv", "array", "ascii", "async", "await", "bin",
  "bool", "breakpoint", "buf", "buffer", "bytearray", "bytes", "callable", "catch", "cfg", "ch",
  "chr", "class", "classmethod", "clear", "clearInterval", "clearTimeout", "clone", "close", "cls", "compile",
  "config", "console", "copy", "copyright", "count", "credits", "ctx", "cur", "db", "decode",
  "defaultdict", "delattr", "dict", "dictionary.h", "die", "dir", "divmod", "echo", "empty", "encode",
  "endswith", "enum", "enumerate", "env", "err", "eval", "exec", "exit", "exports", "extends",
  "false", "fee", "fees", "filter", "finally", "float", "flush", "format", "frozenset", "function",
  "get", "getattr", "globals", "hasattr", "hash", "help", "hex", "id", "impl", "implementation",
  "implements", "include", "include_once", "index", "info", "init", "input", "insert", "instanceof", "int",
  "interface", "isFinite", "isNaN", "isinstance", "isset", "issubclass", "items", "iter", "join", "json",
  "keys", "kwargs", "len", "license", "list", "locals", "map", "match", "max", "memoryview",
  "min", "module", "msg", "namespace", "new", "next", "none", "null", "num", "obj",
  "object", "oct", "ok", "open", "ord", "param", "parseFloat", "parseInt", "path", "pkg",
  "platform", "pop", "pow", "print", "property", "quit", "range", "read", "readonly", "ref",
  "remove", "replace", "repr", "req", "require", "require_once", "res", "return", "reverse", "reversed",
  "round", "seek", "self", "set", "setInterval", "setTimeout", "setattr", "slice", "sort", "sorted",
  "split", "src", "startswith", "staticmethod", "std", "stderr", "stdin", "stdout", "str", "strip",
  "sum", "super", "sys", "tell", "this", "throw", "trait", "true", "try", "tuple",
  "tx", "txt", "type", "undefined", "unset", "update", "url", "use", "val", "values",
  "vars", "version", "write", "yield", "zip"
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
