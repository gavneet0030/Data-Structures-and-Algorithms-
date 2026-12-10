class Solution:
    def arrayChange(self, nums, operations):

        pos = {}

        for i in range(len(nums)):
            pos[nums[i]] = i

        for old, new in operations:

            index = pos[old]

            nums[index] = new

            pos[new] = index

        return nums
