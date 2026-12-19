# 第 19 天：Git 与 GitHub

## 今天做了什么

1. 装了 GitHub Desktop，注册/登录了 GitHub 账号（@aut89）
2. 在 E 盘建了 E:\embedded 工作区，用 git init 把它变成仓库
3. 第一次提交（commit）：初始化：嵌入式学习工作区
4. 发布到 GitHub：https://github.com/aut89/embedded-learning

## 6 条命令

| 命令 | 作用 | 一句话记忆 |
|---|---|---|
| `git status` | 看当前有什么改动 | 体检 |
| `git add .` | 把改动放进暂存区 | 挑东西 |
| `git commit -m "说明"` | 打包成一次提交 | 封箱 |
| `git log --oneline` | 看历史提交 | 查快递单 |
| `git push` | 推到 GitHub | 发货 |
| `git pull` | 拉取远端最新 | 收货 |

## 一个概念

- **本地仓库**：你电脑上 E:\embedded 里的 `.git` 文件夹，记录所有历史
- **远端仓库**：GitHub 上的那个，用来备份 + 给别人看
- `push` 是本地 → 远端，`pull` 是远端 → 本地

## 踩过的坑

- Publish 时报 `description control characters are not allowed`：GitHub Desktop 把 `.git/description` 的默认文本自动填进了描述框，清空那一栏就好了
- 分支名从 `master` 改成了 `main`（GitHub 现在的默认名）
