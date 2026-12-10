# A11《互联网域名信息管理系统》基础接口规范

> **协作原则**：
> 1. **禁用 STL 容器**（不使用 `vector` / `map` / `unordered_map` / `std::sort`），统一使用结构体数组与手写算法。
> 2. **4 人 4 个独立 C++ 类**，全用大二课本基础数据结构（孩子兄弟链表、快速排序、折半查找），工作量 25% 均摊。
> 3. 每人只在自己目录写代码；`member1/2/3` 用纯标准 C++17（不引 EasyX），`member4` 负责 EasyX 界面组装。

---

## 一、公共约定（`common/`，组长维护）

### 1. 基础数据结构：`struct DomainInfo`（`common/DomainInfo.h`）
- `fullDomain`（`char[256]`）：完整域名，统一小写，如 `www.neu.edu.cn`
- `category`（`char[64]`）：分类，如 `教育` / `商业`
- `ip`（`char[20]`）：IPv4 地址，非叶节点可为空
- `hitCount`（`int`）：查询次数（用于统计与排序）

### 2. 树节点结构：`struct TreeNode`（`common/TreeNode.h`）
- `label`（`char[64]`）：当前层单段名称（如 `cn`、`edu`、`neu`、`www`）
- `isValid`（`bool`）：是否为有效域名节点（区分中间过渡节点）
- `info`（`DomainInfo`）：有效域名对应的记录信息
- `firstChild`（`TreeNode*`）：长子指针（向下走一层）
- `nextSibling`（`TreeNode*`）：右兄弟指针（同层向右找兄弟）

### 3. 统一返回码：`enum Status`（`common/Status.h`）
- `OK`（成功）、`ERR_INVALID`（格式非法）、`ERR_EXISTS`（已存在）、`ERR_NOT_FOUND`（未找到）、`ERR_IO`（文件读写失败）

### 4. 数据文件格式（UTF-8 文本/CSV）
每行一条记录：`fullDomain,category,ip,hitCount`

---

## 二、各成员封装的类与核心接口（4 人 4 类）

### Member 1（谢哲贤）`member1_tree/` — `class DomainTree`（域名树核心类）
- **`private`**：`TreeNode* root`、辅助递归函数（禁用拷贝构造与拷贝赋值防浅拷贝）
- **`public`**：
  - `DomainTree()` / `~DomainTree()`：自动初始化虚拟根节点、析构递归释放整棵树
  - `getRoot()`：返回 `TreeNode*`（供 Member 2 的操作类访问树根）
  - `insertDomain(const DomainInfo& info)`：按 `.` 从右往左拆域名并插入孩子兄弟链表 → 返回 `Status`
  - `listByTLD(const char* tld, DomainInfo* outArr, int maxCap, int& outCount)`：按顶层域分类导出该类下全部域名 → 返回 `Status`
  - `getAll(DomainInfo* outArr, int maxCap, int& outCount)`：先序遍历整棵树导出全部有效域名

### Member 2（邓承毓）`../A11_DomainManager/member2_query` — `class DomainOperator`（运维查找与统计类）
- **`private`**：内部辅助函数（如递归释放子树、计算树高）
- **`public`**：
  - `findInTree(DomainTree& tree, const char* fullDomain, DomainInfo& outInfo)`：沿孩子兄弟链表逐层查找 → 返回 `Status`
  - `updateDomain(DomainTree& tree, const char* fullDomain, const DomainInfo& newInfo)`：修改已有域名的分类、IP 等属性 → 返回 `Status`
  - `removeDomain(DomainTree& tree, const char* fullDomain)`：摘链并仅递归释放其 `firstChild` 子树 → 返回 `Status`
  - `getStats(DomainTree& tree, int& outTotal, int& outHeight, ...)`：统计有效域名总数、树高及各顶层域数量

### Member 3（邹国鹏）`member3_io_valid/` — `class DomainDataTool`（IO 校验与优化检索类）
- **`private`**：内部排序缓存数组指针、当前条数与容量（构造/析构管内存）
- **`public`**：
  - `checkDomain(const char* domain)` / `checkIP(const char* ip)`：校验域名与 IPv4 合法性 → 返回 `bool`
  - `loadFile(const char* path, DomainTree& tree)` / `saveFile(const char* path, DomainTree& tree)`：文件读写（读入跳过非法行）→ 返回 `Status`
  - `generateRandom(int count, DomainTree& tree)`：随机生成 `count` 条合法域名并写入树 → 返回 `Status`
  - `quickSort(DomainInfo* arr, int count, int sortBy)`：手写**快速排序**（按域名字典序或查询次数）
  - `binarySearch(const DomainInfo* sortedArr, int count, const char* fullDomain, DomainInfo& outInfo)`：手写**折半查找（优化查询）** → 返回 `Status`
  - `compareSpeed(DomainTree& tree, DomainOperator& op, ...)`：计时对比“树内查找”与“排序+折半查找”的耗时

### Member 4（何丞锐）`member4_ui_app/` — `class DomainUI`（EasyX 界面与集成类）
- **`private`**：组合持有 `DomainTree`、`DomainOperator`、`DomainDataTool` 对象及界面状态
- **`public`**：
  - `run()`：启动 EasyX 界面主循环，串联输入、管理、树形与统计图绘制、查询测速对比

---

## 三、整组标准使用方法（调用顺序）

1. **创建对象**：`DomainUI` 内部实例化 `DomainTree`、`DomainOperator`、`DomainDataTool`（树自动建根）。
2. **三种输入**：人工输入先过 `checkDomain` / `checkIP` 再调 `tree.insertDomain`；文件/随机输入直接调 `tool.loadFile` / `tool.generateRandom`。
3. **增删改查与统计**：删除、修改、树内查、统计调 `DomainOperator`；按顶层域分类调 `tree.listByTLD`。
4. **排序与优化查询**：调 `tree.getAll` 导出数组 → 调 `tool.quickSort` 排序 → 调 `tool.binarySearch` 快速查找，或调 `tool.compareSpeed` 做耗时对比。
5. **退出释放**：程序结束时 `DomainTree` 析构函数自动释放整棵树内存。
6. **个人验收**：每人在自己目录下建一个独立的控制台 `main` 测试入口，实例化自己的类跑通全部方法演示即可。
