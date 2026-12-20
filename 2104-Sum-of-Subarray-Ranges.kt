class Solution {
    fun subArrayRanges(nums: IntArray): Long {
        return sumMax(nums) + sumMax(IntArray(nums.size) { -nums[it] })
    }

    private fun sumMax(a: IntArray): Long {
        val n = a.size
        val st = IntArray(n)
        var top = 0
        var res = 0L
        for (i in 0..n) {
            while (top > 0 && (i == n || a[st[top - 1]] < a[i])) {
                val j = st[--top]
                val left = if (top == 0) -1 else st[top - 1]
                res += a[j].toLong() * (j - left) * (i - j)
            }
            if (i < n) st[top++] = i
        }
        return res
    }
}