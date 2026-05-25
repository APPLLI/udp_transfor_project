# GitHub 上传指南

## 一、在 GitHub 上创建仓库

### 1.1 访问 GitHub
1. 打开浏览器，访问 https://github.com/APPLLI
2. 登录你的账户
3. 点击右上角的 "+" 号，选择 "New repository"

### 1.2 填写仓库信息

**Repository name**: 
```
udp-image-transfer
```

**Description** (可选):
```
基于用户态网络协议栈的UDP图片传输项目 - 树莓派端C语言实现，电脑端Python接收
```

**其他设置**:
- 选择 Public（公开）或 Private（私有）
- ✅ 勾选 "Add a README file"
- ✅ 勾选 "Add .gitignore" - 选择 "C"
- License: 可选择 MIT 或 Apache 2.0

点击 "Create repository"

---

## 二、本地 Git 配置

### 2.1 配置 Git 用户信息（如果还没配置）

```bash
git config --global user.name "APPLLI"
git config --global user.email "your-email@example.com"
```

### 2.2 初始化本地仓库

```bash
cd /home/eeee/practice/2026/udp_practice/udp_transfer_project

# 初始化 Git 仓库
git init

# 添加远程仓库（替换成你的实际仓库地址）
git remote add origin https://github.com/APPLLI/udp-image-transfer.git

# 或使用 SSH（推荐）
git remote add origin git@github.com:APPLLI/udp-image-transfer.git
```

---

## 三、准备上传文件

### 3.1 创建 .gitignore 文件

```bash
cat > .gitignore << 'EOF'
# Build outputs
build/
*.o
*.out
*.exe
my_stack

# Python
__pycache__/
*.py[cod]
*$py.class
*.so
.Python
venv/
env/
*.egg-info/

# IDE
.vscode/
.idea/
*.swp
*.swo
*~

# OS
.DS_Store
Thumbs.db

# Received images (可选)
received_images/
*.jpg
*.png
*.jpeg

# Temporary files
*.tmp
*.log
EOF
```

### 3.2 添加所有文件到 Git

```bash
# 查看当前状态
git status

# 添加所有文件（除了 .gitignore 中排除的）
git add .

# 或逐个添加重要文件
git add README.md
git add CMakeLists.txt
git add config.h
git add main.c
git add app/
git add net/
git add hal/
git add util/
git add pc_receiver/

# 再次查看状态
git status
```

---

## 四、提交和推送

### 4.1 创建第一次提交

```bash
git commit -m "Initial commit: UDP image transfer project

- 完整的用户态网络协议栈实现（以太网、ARP、IP、UDP）
- 树莓派端C语言发送程序
- 电脑端Python接收程序
- 详细的README文档（含网络协议原理讲解）
- 支持图片分片传输和重组"
```

### 4.2 推送到 GitHub

```bash
# 推送到远程仓库（首次推送）
git push -u origin master

# 或推送到 main 分支（GitHub 新默认）
git push -u origin main
```

---

## 五、验证上传成功

### 5.1 检查远程仓库

访问你的仓库页面：
```
https://github.com/APPLLI/udp-image-transfer
```

应该能看到：
- README.md 文件（项目说明）
- 所有源代码文件
- Commit 记录

---

## 六、后续更新

### 6.1 修改代码后更新

```bash
# 修改了某些文件后
git status              # 查看修改
git add 文件名          # 添加修改的文件
git commit -m "描述"    # 提交修改
git push                # 推送到 GitHub
```

### 6.2 常用 Git 命令

```bash
# 查看状态
git status

# 查看历史
git log --oneline

# 查看远程仓库
git remote -v

# 拉取最新代码
git pull

# 创建新分支
git branch feature-branch
git checkout feature-branch
```

---

## 七、完整操作脚本

### 一键上传脚本（复制粘贴执行）

```bash
# 进入项目目录
cd /home/eeee/practice/2026/udp_practice/udp_transfer_project

# 创建 .gitignore
cat > .gitignore << 'EOF'
build/
*.o
my_stack
__pycache__/
*.py[cod]
received_images/
.vscode/
.DS_Store
EOF

# 初始化仓库
git init

# 添加远程仓库（替换成你的实际地址）
git remote add origin https://github.com/APPLLI/udp-image-transfer.git

# 添加文件
git add README.md CMakeLists.txt config.h main.c
git add app/ net/ hal/ util/ pc_receiver/

# 提交
git commit -m "Initial commit: UDP image transfer project"

# 推送
git push -u origin master
```

---

## 八、常见问题

### Q1: 推送失败 - Authentication failed

**原因**: 需要登录 GitHub

**解决**:
```bash
# 使用 HTTPS - 会提示输入用户名和密码
git push -u origin master

# 或使用 SSH（需要先配置 SSH key）
# 1. 生成 SSH key
ssh-keygen -t rsa -b 4096 -C "your-email@example.com"

# 2. 查看公钥
cat ~/.ssh/id_rsa.pub

# 3. 复制公钥，添加到 GitHub Settings -> SSH and GPG keys

# 4. 修改远程地址为 SSH
git remote set-url origin git@github.com:APPLLI/udp-image-transfer.git

# 5. 推送
git push -u origin master
```

### Q2: 推送失败 - Repository not found

**原因**: 仓库地址错误或仓库未创建

**解决**:
1. 确认已在 GitHub 上创建了仓库
2. 检查仓库地址是否正确
```bash
git remote -v
# 应显示: origin https://github.com/APPLLI/udp-image-transfer.git
```

### Q3: 想排除某些文件

**解决**: 编辑 .gitignore 文件
```bash
nano .gitignore
# 添加要排除的文件或目录
```

### Q4: 想修改 README.md

**解决**: 修改后提交
```bash
nano README.md
git add README.md
git commit -m "Update README"
git push
```

---

## 九、推荐仓库设置

### 9.1 About 描述

在仓库页面点击 "About" 旁边的编辑按钮，添加：

**Website**: 可留空或填写你的博客

**Topics** (标签):
```
udp
network-protocol
raspberry-pi
c
python
image-transfer
raw-socket
network-stack
```

### 9.2 创建 Release

点击 "Releases" -> "Create a new release":

**Tag version**: `v1.0.0`
**Release title**: `Initial release - UDP Image Transfer v1.0`
**Description**:
```
## 功能特性
- ✅ 完整的用户态网络协议栈（以太网、ARP、IP、UDP）
- ✅ 树莓派端C语言实现，从零构建协议头部
- ✅ 电脑端Python接收程序
- ✅ 图片分片传输与重组
- ✅ 详细的README文档（含网络原理讲解）

## 使用方法
参考 README.md 的详细使用步骤
```

---

## 十、仓库链接

完成后，你的仓库地址将是：
```
https://github.com/APPLLI/udp-image-transfer
```

可以分享给其他人查看和使用！