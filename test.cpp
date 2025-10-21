vector<vector<int> > threeSum(vector<int>& num)
{
    //首先要对数组排序
    sort(num.begin(), num.end());
    vector<vector<int>>vv;
    int i = 0, n = num.size();
    while (i < n)
    {
        //首先固定一个数
        int a = num[i];
        int left = i + 1, right = n - 1;
        while (left < right)
        {
            if (num[left] + num[right] > -a)right--;
            else if (num[left] + num[right] < -a)left++;
            else
            {
                //如果两个相加等于-a，说明找到了
                vv.push_back({ a,num[left],num[right] });
                //然后缩小范围继续找，但是要跳过重复值
                int b = num[left], c = num[right];
                while (num[left] == b)left++;
                while (num[right] == c)right--;
            }
        }
        //当枚举完一个数之后，就要枚举第二个数,但也要跳过重复值
        while (num[i] == a)i++;
    }
    return vv;
}
vector<int> twoSum(vector<int>& nums, int target)
{
    //利用哈希表将数字与对应的下标保存起来
    //从左向右遍历数组，当遍历一个数字时，先看哈希表中是否有t-num[i]的数存在，如果存在
    //则返回对应的下标，如果不存在则将该数字添加到哈希表中
    unordered_map<int, int> hash;
    for (int i = 0; i < nums.size(); i++)
    {
        if (hash.count(target - nums[i]))
        {
            //如果存在则将对应的数组返回
            return { hash[target - nums[i]] + 1,i + 1 };
        }
        //如果没有则将当前数添加到哈希表中
        hash[nums[i]] = i;
    }
    return vector<int>();
}
int MoreThanHalfNum_Solution(vector<int>& nums)
{
    //遍历数组，统计每个数字出现的次数
    unordered_map<int, int>hash;
    for (auto& it : nums)
    {
        hash[it]++;
    }
    //然后遍历哈希表，看哪个数字的个数大于数组的长度一半
    for (auto& h : hash)
    {
        if (h.second > nums.size() / 2)
            return h.first;
    }
    return -1;
}
TreeNode* Mirror(TreeNode* pRoot)
{
    if (pRoot == nullptr)return nullptr;

    //交换左右子树
    swap(pRoot->left, pRoot->right);
    //然后递归到左边继续交换
    Mirror(pRoot->left);
    //递归到右边继续交换
    Mirror(pRoot->right);
    return pRoot;
}
TreeNode* mergeTrees(TreeNode* t1, TreeNode* t2)
{
    if (t1 == NULL && t2 == NULL)return nullptr;
    if (t1 == NULL)return t2;
    if (t2 == NULL)return t1;

    TreeNode* head = new TreeNode(t1->val + t2->val);
    head->left = mergeTrees(t1->left, t2->left);
    head->right = mergeTrees(t1->right, t2->right);
    return head;

    // write code here
}
bool isCompleteTree(TreeNode* root)
{
    //完全二叉树，一旦最后面出现空了，那么后面就不能再出现结点了
    //利用层序遍历，当只要遍历到空，就停止遍历
    //再去队列中查看是否还有不为空的结点
    queue<TreeNode*>q;
    //首先将根结点入队列
    q.push(root);
    while (!q.empty())
    {
        //将队头元素出去的同时再将它的左右孩子入队列
        TreeNode* cur = q.front();
        q.pop();
        if (cur == nullptr)break;
        q.push(cur->left);
        q.push(cur->right);
    }
    while (q.size())
    {
        if (q.front() != nullptr)return false;
        q.pop();
    }
    return true;
}


#include <iostream>
using namespace std;

/**
 * 汉诺塔递归函数
 * n代表的意思        要移动的盘子数量
 * start代表的意思    起始柱子（初始为'A'）
 * aux代表的意思      辅助柱子（初始为'B'）
 * target代表的意思   目标柱子（初始为'C'）
 */
void hanoi(int n, char start, char aux, char target) {
    // 递归终止条件：只有1个盘子时，直接从起始柱移到目标柱
    if (n == 1) {
        cout << "将盘子 " << n << " 从 " << start << " 移到 " << target << endl;
        return;
    }

    //1：将n-1个盘子从起始柱移到辅助柱（此时目标柱作为临时辅助）
    hanoi(n - 1, start, target, aux);

    //2：将第n个盘子（最大的盘子）从起始柱直接移到目标柱
    cout << "将盘子 " << n << " 从 " << start << " 移到 " << target << endl;

    //3：将n-1个盘子从辅助柱移到目标柱（此时起始柱作为临时辅助）
    hanoi(n - 1, aux, start, target);
}

int main() {
    int num; // 盘子数量
    cout << "请输入汉诺塔的盘子数量：";
    cin >> num;

    // 调用递归函数：起始柱'A'，辅助柱'B'，目标柱'C'
    hanoi(num, 'A', 'B', 'C');

    return 0;
}