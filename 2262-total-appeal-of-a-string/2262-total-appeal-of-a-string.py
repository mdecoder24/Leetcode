class Solution:
  def appealSum(self, s: str) -> int:
    ans = 0
    dp = 0
    ls= {}

    for i, c in enumerate(s):
      dp += i - ls.get(c, -1)
      ans += dp
      ls[c] = i

    return ans