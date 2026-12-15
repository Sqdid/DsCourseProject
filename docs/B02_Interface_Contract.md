# B02《线段树及其应用——高铁区间余票调度系统》基础接口规范

> **协作原则**：
> 1. **基于 C++17 STL 框架**（允许并推荐使用 `std::vector`、`std::string` 等标准容器与模板类）。
> 2. **4 人 4 个独立 C++ 类**，25% 均摊：STL 线段树 ADT + 高铁区间余票业务 + 并发性能压测与 IO + EasyX 铁路热力图可视化。
> 3. 每人只在自己目录写代码；`member1/2/3` 用纯标准 C++17（不引 EasyX），`member4` 负责 EasyX 界面组装。

---

## 一、公共约定（`common/`，组长维护）

### 1. 统一返回码：`enum B02Status`（`common/B02Status.h`）
- `OK`：成功
- `ERR_RANGE`：站点编号或区间越界（要求 $0 \le l \le r < n$）
- `ERR_NO_TICKET`：余票不足，无法购票
- `ERR_INVALID`：参数非法（如票数 $\le 0$、起点 $\ge$ 终点）
- `ERR_IO`：文件读写失败

### 2. 公共结构体（`common/B02Types.h`）
- **`struct RangeStats`**（区间统计结果）：
  - `sumVal`（`long long`）：区间总量
  - `minVal`（`long long`）：区间最小值
  - `maxVal`（`long long`）：区间最大值
- **`struct OrderRecord`**（购票/退票订单）：
  - `orderId`（`int`）：订单编号
  - `fromStation`（`int`）：起点站下标
  - `toStation`（`int`）：终点站下标（占用区间为 `[fromStation, toStation - 1]`）
  - `count`（`int`）：票数
  - `type`（`int`）：`0` 表示购票，`1` 表示退票
- **`struct BenchResult`**（性能对比结果）：
  - `stationCount`（`int`）：站点数
  - `opCount`（`int`）：订单/查询总操作次数
  - `segTreeMs`（`double`）：线段树总耗时（毫秒）
  - `bruteForceMs`（`double`）：暴力数组对照总耗时（毫秒）

### 3. 标准测试文件格式（UTF-8 纯文本，`data/`）
- **线路与订单文件**：
  - 第 1 行：`站点数 初始座位数`
  - 第 2 行：各站点名称（空格分隔，如 `北京 秦皇岛 沈阳 长春 哈尔滨`）
  - 后续每行一条操作：`BUY 起点 终点 票数` / `REFUND 起点 终点 票数` / `QUERY 起点 终点`

---

## 二、各成员封装的类与核心接口（4 人 4 类）

### Member 1（谢哲贤，组长）`member1_segtree_adt/` — `template<typename T> class SegmentTree`（STL 线段树 ADT）
- **`private`**：基于 `std::vector` 的树节点数组（存 `sum`、`min`、`max`，**不使用懒标记**）、元素个数 `n`、内部递归 `build` / `pushUp` / `update` / `query`
- **`public`**：
  - `build(const std::vector<T>& initData)`：$O(n)$ 建树 → 返回 `B02Status`
  - `pointUpdate(int idx, T newVal)`：$O(\log n)$ 单点修改 → 返回 `B02Status`
  - `rangeAdd(int l, int r, T delta)`：区间 `[l, r]` 统一加/减（无懒标记，直接更新区间内各叶子并自底向上 `pushUp`）→ 返回 `B02Status`
  - `rangeQuery(int l, int r, RangeStats& outStats)`：$O(\log n)$ 一次查出区间总量、最小值、最大值 → 返回 `B02Status`
  - `size()`：返回当前维护的区间段数

### Member 2（邓承毓）`member2_ticket_sys/` — `class TicketSystem`（高铁区间余票核心业务类）
- **`private`**：持有 `SegmentTree<long long>`、站点名 `std::vector<std::string>`、初始座位数 `capacity`、历史订单列表 `std::vector<OrderRecord>`
- **`public`**：
  - `initLine(const std::vector<std::string>& stations, int seats)`：初始化高铁线路与各区间初始余票 → 返回 `B02Status`
  - `queryRemain(int from, int to, long long& outRemain)`：查 `[from, to - 1]` 最小余票（即最多可购张数）→ 返回 `B02Status`
  - `buyTicket(int from, int to, int count)`：先查余票是否足够，足够则区间 `-count` 并记订单 → 返回 `B02Status`
  - `refundTicket(int from, int to, int count)`：区间 `+count`（不超过上限）并记订单 → 返回 `B02Status`
  - `adjustCapacity(int delta)`：临时加挂/缩编车厢（全线区间统一加减座位数）→ 返回 `B02Status`
  - `getSectionStats(int from, int to, RangeStats& outStats, double& outLoadRate)`：查询某区段最小/最大/总余票与平均上座率
  - `getAllSegmentSeats(std::vector<long long>& outSeats)`：导出每一相邻区间的当前余票（供 EasyX 画铁轨热力图）

### Member 3（邹国鹏）`member3_io_bench/` — `class TicketBenchTool`（数据 IO、并发模拟与性能对比类）
- **`private`**：暴力数组对照组实现（供同条件测速与正确性对拍）
- **`public`**：
  - `loadFromFile(const std::string& path, TicketSystem& sys)`：从文本加载线路并批量执行订单 → 返回 `B02Status`
  - `saveStatsReport(const std::string& path, const TicketSystem& sys, const BenchResult& bench)`：保存运行统计与压测报告 → 返回 `B02Status`
  - `generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders)`：随机生成春运模拟购票/退票流
  - `runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult)`：在相同随机操作流下对比**线段树 vs 暴力数组**耗时并校验结果一致

### Member 4（何丞锐）`member4_ui_app/` — `class TicketUI`（EasyX 铁路热力图与系统集成类）
- **`private`**：组合持有 `TicketSystem`、`TicketBenchTool` 与界面状态
- **`public`**：
  - `run()`：启动 EasyX 主循环，绘制高铁线路图（各段铁轨按余票占比显示绿/黄/红热力）、响应选站买票/退票/调座、展示上座率与“线段树 vs 暴力法”耗时对比柱状图

---

## 三、整组标准使用方法（调用顺序）

1. **初始化线路**：手动录入、随机生成或调 `tool.loadFromFile` 初始化 `TicketSystem`（内部自动建好 `SegmentTree`）。
2. **购票与退票**：UI 获取起止站与张数 → 调 `sys.buyTicket` / `sys.refundTicket` / `sys.queryRemain`，根据返回码弹窗提示（如 `ERR_NO_TICKET` 提示余票不足）。
3. **热力图与统计刷新**：每次操作后调 `sys.getAllSegmentSeats` 和 `sys.getSectionStats`，EasyX 实时重绘各段铁轨颜色、余票数字与上座率。
4. **性能对比压测**：点击压测按钮调 `tool.runBenchmark(10000, 1000, 100000, result)`，直接展示线段树与暴力法的耗时差距与加速比。
5. **个人独立验收**：每人直接在自己目录下建一个独立控制台 `main` 测试入口，跑通自己类的全部接口即可。
