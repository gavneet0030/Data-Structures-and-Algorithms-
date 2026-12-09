class Solution:
    def matchReplacement(self, s, sub, mappings):

        mapping = {}

        for old, new in mappings:
            if old not in mapping:
                mapping[old] = set()
            mapping[old].add(new)

        n = len(s)
        m = len(sub)

        for i in range(n - m + 1):
            valid = True

            for j in range(m):
                if s[i + j] == sub[j]:
                    continue

                if sub[j] not in mapping or s[i + j] not in mapping[sub[j]]:
                    valid = False
                    break

            if valid:
                return True

        return False
