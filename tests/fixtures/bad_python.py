# Bad naming: cryptic identifiers, style violations, meaningless names
class xProc:
    def DoThing(self, x, y, zzz):
        tmp = x + y
        blah = tmp * zzz
        RESULT = blah
        return RESULT

    def calcX(self, qwerty, asdf):
        retval = qwerty / asdf
        return retval
