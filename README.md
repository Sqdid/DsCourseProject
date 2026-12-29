# 数据结构课程设计（B131000920）

## 1. 文件构成

```text
CourseProject/
├── README.md
├── docs/                       # 接口及开发文档
├── A11_DomainManager/          # A11：互联网域名信息管理系统
│   ├── common/                 # 公共数据类型、自定义字符串及域名拆分
│   ├── member1_tree/           # DomainTree：域名树的构建、插入与遍历
│   ├── member2_query/          # DomainOperator：查询、修改、删除与统计
│   ├── member3_io_valid/       # DomainDataTool：校验、文件读写、排序与查找
│   └── member4_ui_app/         # DomainUI：EasyX 界面与程序入口
│       ├── DomainUI.h
│       ├── DomainUI.cpp
│       ├── main.cpp
│       └── domains.txt         # 域名数据文件
└── B02_SegmentTree/            # B02：线段树及其应用
    ├── common/                 # 公共状态码、区间统计、订单及压测数据类型
    ├── member1_segtree_adt/    # SegmentTree：带懒标记的线段树 ADT
    │   ├── SegmentTree.h
    │   ├── build.cpp
    │   ├── pointUpdate.cpp
    │   ├── pushUp.cpp
    │   ├── rangeAdd.cpp
    │   ├── rangeQuery.cpp
    │   ├── size.cpp
    │   └── test_b02_m1.cpp     # 线段树控制台测试入口
    ├── member2_ticket_sys/     # TicketSystem：高铁区间余票管理
    ├── member3_io_bench/       # TicketBenchTool：文件读写及性能测试
    └── member4_ui_app/         # TicketUI：EasyX 界面与程序入口
        ├── TicketUI.h
        ├── TicketUI.cpp
        ├── main.cpp
        ├── line.txt            # 线路及初始订单数据文件
        ├── report.txt          # 统计报告
        └── temp_stub.cpp       # 临时替代实现（整组编译时不参与）
```

## 2. 编译环境

- Windows + MSYS2 UCRT64 / MinGW-w64（`g++`）
- C++17
- 图形界面程序需要与 MinGW-w64 架构匹配的 EasyX 库（`graphics.h`、`libeasyxw.a`）；控制台测试不需要 EasyX。

以下命令均使用 **PowerShell**，从仓库根目录执行。确保 `g++` 已加入 PATH，且 EasyX 头文件和库已配置到编译器的搜索路径；若安装在其他目录，在编译命令中添加对应的 `-I` 和 `-L` 参数。

## 3. A11 编译与运行

### 3.1 整组图形界面程序

```powershell
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE `
    A11_DomainManager/common/String.cpp `
    A11_DomainManager/common/splitDomain.cpp `
    A11_DomainManager/member1_tree/DomainTree.cpp `
    A11_DomainManager/member1_tree/destoryTree.cpp `
    A11_DomainManager/member1_tree/getAll.cpp `
    A11_DomainManager/member1_tree/getRoot.cpp `
    A11_DomainManager/member1_tree/insertDomain.cpp `
    A11_DomainManager/member1_tree/listByTLD.cpp `
    A11_DomainManager/member2_query/DomainOperator.cpp `
    A11_DomainManager/member2_query/findInTree.cpp `
    A11_DomainManager/member3_io_valid/checkDomain_checkIP.cpp `
    A11_DomainManager/member3_io_valid/DomainDataTool.cpp `
    A11_DomainManager/member3_io_valid/load_save.cpp `
    A11_DomainManager/member3_io_valid/search_sort.cpp `
    A11_DomainManager/member4_ui_app/DomainUI.cpp `
    A11_DomainManager/member4_ui_app/main.cpp `
    -o A11_DomainManager/member4_ui_app/a11_app.exe `
    -leasyxw -lgdi32 -lcomdlg32 -lole32 -lmsimg32 -lwinmm

Push-Location A11_DomainManager/member4_ui_app
.\a11_app.exe
Pop-Location
```

从 `member4_ui_app` 运行，以便程序访问相对路径下的 `domains.txt`。

### 3.2 域名树控制台测试（如本地存在 `test_m1.cpp`）

```powershell
g++ -std=c++17 -O2 `
    A11_DomainManager/common/String.cpp `
    A11_DomainManager/common/splitDomain.cpp `
    A11_DomainManager/member1_tree/DomainTree.cpp `
    A11_DomainManager/member1_tree/destoryTree.cpp `
    A11_DomainManager/member1_tree/getAll.cpp `
    A11_DomainManager/member1_tree/getRoot.cpp `
    A11_DomainManager/member1_tree/insertDomain.cpp `
    A11_DomainManager/member1_tree/listByTLD.cpp `
    A11_DomainManager/member2_query/DomainOperator.cpp `
    A11_DomainManager/member2_query/findInTree.cpp `
    A11_DomainManager/member1_tree/test_m1.cpp `
    -o A11_DomainManager/member1_tree/test_m1.exe

.\A11_DomainManager\member1_tree\test_m1.exe
```

`test_m1.cpp` 目前由 `.gitignore` 忽略，因此仅在该文件存在于本地时使用此命令。

## 4. B02 编译与运行

### 4.1 整组图形界面程序

```powershell
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE `
    B02_SegmentTree/member1_segtree_adt/build.cpp `
    B02_SegmentTree/member1_segtree_adt/pointUpdate.cpp `
    B02_SegmentTree/member1_segtree_adt/pushUp.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeAdd.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeQuery.cpp `
    B02_SegmentTree/member1_segtree_adt/size.cpp `
    B02_SegmentTree/member2_ticket_sys/TicketSystem.cpp `
    B02_SegmentTree/member3_io_bench/load_save.cpp `
    B02_SegmentTree/member3_io_bench/TicketBenchTool.cpp `
    B02_SegmentTree/member4_ui_app/TicketUI.cpp `
    B02_SegmentTree/member4_ui_app/main.cpp `
    -o B02_SegmentTree/member4_ui_app/b02_app.exe `
    -leasyxw -lgdi32 -lcomdlg32 -lole32 -lmsimg32 -lwinmm

Push-Location B02_SegmentTree/member4_ui_app
.\b02_app.exe
Pop-Location
```

从 `member4_ui_app` 运行，以便程序加载 `line.txt` 并将报告写入 `report.txt`。整组程序使用 `member3_io_bench` 的正式实现，**不要同时编译 `temp_stub.cpp`**，否则会产生重复定义。

### 4.2 线段树 ADT 控制台测试

```powershell
g++ -std=c++17 -O2 `
    B02_SegmentTree/member1_segtree_adt/build.cpp `
    B02_SegmentTree/member1_segtree_adt/pointUpdate.cpp `
    B02_SegmentTree/member1_segtree_adt/pushUp.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeAdd.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeQuery.cpp `
    B02_SegmentTree/member1_segtree_adt/size.cpp `
    B02_SegmentTree/member1_segtree_adt/test_b02_m1.cpp `
    -o B02_SegmentTree/member1_segtree_adt/test_b02_m1.exe

.\B02_SegmentTree\member1_segtree_adt\test_b02_m1.exe
```

整组编译时不要加入独立测试入口（`test_m1.cpp`、`test_b02_m1.cpp`），以免与图形界面的 `main.cpp` 产生重复的 `main()` 定义。
