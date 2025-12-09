import os
import subprocess
from typing import Optional

# --- 1. 工具函数实现 ---

def list_files(path: str = ".") -> str:
    """列出目录下的文件"""
    try:
        files = os.listdir(path)
        return "\n".join(files) if files else "目录是空的"
    except Exception as e:
        return f"出错: {str(e)}"

def read_file(path: str) -> str:
    """读取文件内容"""
    try:
        if not os.path.exists(path):
            return f"错误: 文件 '{path}' 不存在"
        with open(path, "r", encoding="utf-8") as f:
            return f.read()
    except Exception as e:
        return f"读取出错: {str(e)}"

def write_file(path: str, content: str) -> str:
    """写入文件（如果存在则覆盖）"""
    try:
        # 自动创建父目录
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        return f"成功写入文件: {path}"
    except Exception as e:
        return f"写入出错: {str(e)}"

def run_shell(command: str) -> str:
    """执行 Shell 命令"""
    # 安全警告：实际产品中这里需要极其严格的沙箱，这里为了演示不做限制
    try:
        result = subprocess.run(
            command, 
            shell=True, 
            capture_output=True, 
            text=True,
            timeout=30 # 防止死循环
        )
        output = result.stdout
        if result.stderr:
            output += f"\n[STDERR]\n{result.stderr}"
        return output.strip() or "命令执行成功，无输出"
    except Exception as e:
        return f"执行命令出错: {str(e)}"

# --- 2. 注册工具 ---
# 这一步把函数名映射到具体的 Python 函数
AVAILABLE_TOOLS = {
    "list_files": list_files,
    "read_file": read_file,
    "write_file": write_file,
    "run_shell": run_shell,
}

# --- 3. 工具说明书 (Schema) ---
# 告诉 AI 怎么用这些工具
TOOLS_SCHEMA = [
    {
        "type": "function",
        "function": {
            "name": "list_files",
            "description": "列出当前目录的文件。",
            "parameters": {"type": "object", "properties": {"path": {"type": "string"}}}
        }
    },
    {
        "type": "function",
        "function": {
            "name": "read_file",
            "description": "读取某个文件的完整内容。当你想查看代码或文档时使用。",
            "parameters": {
                "type": "object", 
                "properties": {"path": {"type": "string", "description": "文件路径"}},
                "required": ["path"]
            }
        }
    },
    {
        "type": "function",
        "function": {
            "name": "write_file",
            "description": "创建新文件或覆盖现有文件。写代码时使用。",
            "parameters": {
                "type": "object", 
                "properties": {
                    "path": {"type": "string", "description": "保存路径"},
                    "content": {"type": "string", "description": "文件内容"}
                },
                "required": ["path", "content"]
            }
        }
    },
    {
        "type": "function",
        "function": {
            "name": "run_shell",
            "description": "在终端执行 Shell 命令。比如运行 python 脚本、安装依赖、git 操作等。",
            "parameters": {
                "type": "object", 
                "properties": {"command": {"type": "string", "description": "要执行的命令"}},
                "required": ["command"]
            }
        }
    }
]