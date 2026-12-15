# 团队 Git 日常协作与推送指南

本指南用于《数据结构课程设计（A11 + B02）》4 人小组日常协作。由于**每人只在自己专属文件夹内写代码、互不冲突**，全员统一在 **`dev` 分支**直接拉取与推送即可（**不要直接推送到 `main`**）。

- **仓库地址**：`https://github.com/liarr23/DsCourseProject.git`
- **日常开发分支**：`dev`（全员共用）
- **稳定发布分支**：`main`（仅阶段联调通过后由组长从 `dev` 合并）

---

## 一、成员专属目录对照表

| 成员 | 姓名 | A11 专属目录 | B02 专属目录 |
| :---: | :---: | :--- | :--- |
| Member 1（组长） | 谢哲贤 | `A11_DomainManager/member1_tree/` | `B02_SegmentTree/member1_segtree_adt/` |
| Member 2 | 邓承毓 | `A11_DomainManager/member2_query/` | `B02_SegmentTree/member2_ticket_sys/` |
| Member 3 | 邹国鹏 | `A11_DomainManager/member3_io_valid/` | `B02_SegmentTree/member3_io_bench/` |
| Member 4 | 何丞锐 | `A11_DomainManager/member4_ui_app/` | `B02_SegmentTree/member4_ui_app/` |

> **协作铁律**：
> 1. **只改自己文件夹**下的代码与个人验收程序，不要修改别人文件夹。
> 2. `common/` 公共头文件由组长统一维护，需要改动先在群里说。
> 3. **禁止提交**编译产物（`.exe`/`.obj`/`build/`）、无用库文件（`.lib`/`.dll`/`.a`）和 IDE 缓存。

---

## 二、首次上手（只需要做一次）

1. **配置个人 Git 信息**（如果之前没配过）：
   ```powershell
   git config --global user.name "你的名字或GitHub用户名"
   git config --global user.email "你的GitHub邮箱"
   ```

2. **克隆仓库并切换到 `dev` 分支**：
   ```powershell
   git clone https://github.com/liarr23/DsCourseProject.git
   cd DsCourseProject
   git checkout dev
   ```

---

## 三、日常开发与推送流程（4 步搞定）

### 第 1 步：开工前先拉最新代码
```powershell
git checkout dev
git pull origin dev
```

### 第 2 步：在自己目录写代码 & 跑通个人测试
- 确认只改动了自己对应的 `memberX_*` 目录。

### 第 3 步：检查改动并提交
提交前先跑 `git status` 确认没误改别人文件或夹带编译垃圾：
```powershell
git status
git add .
git commit -m "feat(A11): 简述你本次完成了什么功能"
```
> **提交信息前缀约定**：`feat(A11):` / `feat(B02):` 新增功能、`fix(A11):` 修复 Bug、`test(A11):` 补充测试、`docs:` 更新文档。

### 第 4 步：拉取一次并推送到 `dev`
（防止你写代码期间有队友刚好推了新提交）
```powershell
git pull origin dev
git push origin dev
```

---

## 四、常见问题速查

1. **推送时提示 `rejected (fetch first)`**
   - 说明刚才有队友先推了一版，先执行 `git pull origin dev`（若弹出合并提交界面直接保存退出即可），再执行 `git push origin dev`。
2. **发现自己误改了别人的文件（还没提交）**
   - 用下面命令还原单个误改文件：
     ```powershell
     git checkout -- 误改的文件路径
     ```
3. **不确定当前在哪个分支**
   - 运行 `git branch`，确保带 `*` 号的是 `dev`。
