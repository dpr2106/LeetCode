class Solution {
    fun isPrefixString(s: String, words: Array<String>): Boolean {
        var i = 0
        for (w in words) {
            if (!s.startsWith(w, i)) return false
            i += w.length
            if (i == s.length) return true
        }
        return false
    }
}