#include "dictionary.h"
#include "dict_core_data.h"
#include <string.h>

const char *const core_words[] = {
  "a", "about", "above", "account", "act", "active", "add", "address", "admin", "after",
  "again", "air", "all", "almost", "along", "also", "always", "amount", "an", "and",
  "animal", "another", "answer", "any", "api", "append", "apple", "are", "argument", "around",
  "array", "as", "ask", "at", "attribute", "authenticate", "author", "average", "away", "back",
  "balance", "base", "batch", "be", "beauty", "because", "been", "before", "began", "begin",
  "behind", "being", "below", "between", "big", "binary", "bird", "black", "block", "blue",
  "body", "book", "boolean", "border", "both", "bottom", "boy", "branch", "bucket", "build",
  "builder", "busy", "but", "button", "by", "cache", "calculate", "calculator", "call", "callback",
  "came", "can", "cancel", "capacity", "car", "card", "carry", "cart", "category", "cell",
  "change", "channel", "charge", "character", "chart", "check", "child", "chunk", "city", "class", "clear",
  "client", "close", "cloud", "cluster", "code", "color", "column", "come", "command", "comment",
  "commit", "common", "compare", "compile", "complete", "component", "compute", "connect", "connection", "constant",
  "container", "construct", "content", "context", "control", "convert", "copy", "core", "correct", "could", "count",
  "counter", "country", "create", "credential", "currency", "current", "cursor", "customer", "cut", "data",
  "database", "date", "day", "debug", "decode", "decrement", "default", "define", "delete", "delivery",
  "delta", "dependency", "deploy", "depth", "description", "destination", "detail", "device", "did", "different",
  "dimension", "directory", "disable", "discount", "dispatch", "display", "distance", "do", "document", "does",
  "domain", "done", "door", "down", "download", "draft", "draw", "driver", "duration", "during",
  "each", "early", "earth", "east", "easy", "eat", "element", "email", "empty", "enable",
  "encode", "encrypt", "end", "endpoint", "engine", "english", "enough", "entity", "entry", "environment",
  "error", "escape", "even", "event", "ever", "every", "example", "execute", "exit", "expire",
  "export", "expression", "extension", "external", "extract", "eye", "face", "factor", "factory", "fall",
  "family", "far", "farm", "fast", "father", "feel", "feet", "fetch", "few", "field",
  "file", "filter", "find", "first", "fish", "five", "fix", "flag", "flush", "fly",
  "folder", "follow", "font", "food", "footer", "for", "form", "format", "formatter", "found",
  "four", "frame", "friend", "from", "front", "full", "function", "game", "gateway", "gave",
  "generate", "generator", "get", "girl", "give", "global", "go", "gold", "good", "got",
  "graph", "great", "green", "ground", "group", "grow", "had", "half", "hand", "handle",
  "handler", "happen", "happy", "hard", "has", "hash", "have", "he", "head", "header",
  "hear", "heard", "heavy", "height", "help", "helper", "her", "here", "hidden", "high",
  "him", "his", "history", "home", "hope", "horse", "host", "hot", "hour", "house",
  "how", "hundred", "i", "icon", "idea", "identifier", "identity", "if", "image", "import",
  "in", "increment", "index", "inner", "input", "insert", "instance", "instead", "integer", "interface",
  "internal", "interval", "into", "invalid", "invoice", "is", "it", "item", "iterator", "its",
  "job", "just", "keep", "kernel", "key", "keyword", "kind", "know", "label", "land", "language",
  "large", "last", "late", "latency", "later", "laugh", "layer", "layout", "learn", "leave",
  "left", "length", "less", "letter", "level", "library", "license", "life", "lifecycle", "light",
  "like", "limit", "line", "list", "little", "live", "local", "locale", "location", "lock",
  "logger", "login", "logout", "long", "look", "lookup", "loop", "love", "low", "machine",
  "main", "make", "man", "manager", "many", "map", "margin", "marker", "master", "match",
  "matrix", "matter", "max", "may", "me", "mean", "meaning", "measure", "media", "member",
  "memory", "men", "menu", "merchant", "merge", "message", "metadata", "method", "metric", "middleware", "might",
  "migration", "mile", "mind", "mine", "miss", "mode", "model", "module", "monitor", "more",
  "morning", "most", "mother", "mount", "mountain", "move", "much", "must", "mutation", "my",
  "name", "namespace", "navigate", "near", "need", "nested", "network", "never", "new", "next",
  "night", "no", "node", "noise", "north", "not", "nothing", "notice", "notification", "now",
  "number", "object", "of", "off", "offset", "often", "oh", "old", "on", "once",
  "one", "only", "open", "operation", "operator", "option", "or", "order", "origin", "other",
  "our", "out", "outer", "output", "over", "overflow", "override", "own", "owner", "package",
  "packet", "padding", "page", "paper", "parent", "parse", "parser", "part", "partition", "pass",
  "password", "pattern", "payload", "payment", "pending", "people", "permission", "person", "phonetic", "picture",
  "piece", "pipeline", "place", "plain", "plan", "plant", "platform", "play", "plugin", "point",
  "pointer", "policy", "pool", "popup", "port", "portal", "pose", "position", "possible", "power",
  "prefix", "preset", "preview", "price", "primary", "priority", "private", "problem", "process", "processor",
  "produce", "product", "profile", "program", "project", "prompt", "property", "protect", "prototype", "prove",
  "provide", "provider", "proxy", "public", "publish", "pull", "push", "put", "qty", "qualify",
  "quality", "quantity", "query", "question", "queue", "quick", "quiet", "quite", "radius", "ran",
  "random", "range", "rate", "ratio", "read", "ready", "real", "reason", "receive", "record",
  "recursive", "red", "redirect", "reducer", "refresh", "region", "register", "registry", "regular", "relation",
  "relative", "release", "remember", "remove", "rename", "render", "renderer", "report", "repository", "representation",
  "request", "require", "resolve", "resolver", "resource", "respect", "response", "restore", "result", "retry",
  "return", "reverse", "right", "river", "road", "rock", "role", "rollback", "room", "root",
  "round", "route", "router", "routine", "rule", "run", "runtime", "sad", "safe", "said",
  "same", "sample", "sang", "sanitize", "saw", "say", "scalar", "scale", "scanner", "schedule",
  "scheduler", "schema", "school", "science", "scope", "score", "screen", "script", "scroll", "sea",
  "search", "second", "secondary", "section", "secure", "see", "seem", "seen", "selector", "self",
  "semantic", "send", "sentence", "sequence", "serialize", "server", "service", "session", "set", "setting", "several",
  "shall", "shape", "shard", "she", "ship", "short", "should", "show", "side", "sign",
  "signal", "simple", "since", "sing", "single", "sister", "sit", "six", "size", "skeleton",
  "sleep", "slice", "slow", "slug", "small", "snapshot", "snow", "so", "socket", "some",
  "something", "song", "soon", "sort", "sound", "soundex", "source", "south", "space", "speak",
  "special", "spell", "spinner", "split", "stable", "stack", "stage", "standard", "star", "start",
  "state", "status", "stay", "step", "still", "stood", "stop", "storage", "store", "story",
  "straight", "stream", "street", "strict", "string", "strong", "structure", "stub", "style", "subject",
  "submit", "subsystem", "subtotal", "such", "suffix", "suggest", "suggester", "suit", "sum", "summary",
  "summer", "sun", "support", "sure", "surface", "sync", "syntax", "system", "tab", "table",
  "tag", "take", "talk", "tall", "target", "task", "tax", "team", "technical", "tell",
  "template", "ten", "tenant", "term", "terminal", "test", "than", "thank", "that", "the",
  "their", "them", "theme", "then", "there", "these", "they", "thing", "think", "third",
  "this", "those", "though", "thought", "thread", "three", "threshold", "throttle", "through", "thumbnail",
  "time", "timeout", "timer", "timestamp", "title", "to", "together", "toggle", "token", "told",
  "too", "took", "toolbar", "tooltip", "top", "total", "toward", "town", "toy", "track",
  "transaction", "transfer", "transform", "transition", "translate", "traversal", "tree", "trigger", "true", "truncate",
  "try", "turn", "two", "type", "typo", "under", "understand", "unique", "unit", "until",
  "up", "update", "upload", "upon", "us", "use", "user", "username", "usr", "utility",
  "valid", "validate", "validation", "validator", "value", "variable", "variant", "vector", "vendor", "verbose",
  "version", "very", "view", "viewport", "violation", "virtual", "visible", "voice", "volume", "voucher",
  "walk", "wallet", "want", "warehouse", "warm", "warning", "was", "wash", "watch", "water",
  "way", "we", "weather", "weight", "well", "went", "were", "west", "what", "wheel",
  "when", "where", "which", "while", "white", "who", "whole", "why", "wide", "widget",
  "width", "wild", "will", "wind", "window", "winter", "with", "without", "wizard", "woman",
  "wood", "word", "work", "worker", "workflow", "world", "would", "wrapper", "write", "wrong",
  "year", "yellow", "yes", "yet", "you", "young", "your", "zone"
};
const int core_words_count = sizeof(core_words) / sizeof(core_words[0]);

bool
in_core_dict (const char *word)
{
  int low = 0, high = core_words_count - 1;
  while (low <= high)
    {
      int mid = low + (high - low) / 2;
      int cmp = strcmp (core_words[mid], word);
      if (cmp == 0) return true;
      if (cmp < 0) low = mid + 1;
      else high = mid - 1;
    }
  return false;
}
