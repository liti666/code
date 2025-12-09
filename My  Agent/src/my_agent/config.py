import json
from pathlib import Path
from typing import Optional
from pydantic import BaseModel

# 定义配置文件的存储路径：用户主目录下的 .my-agent 文件夹
# Windows: C:\Users\你的用户名\.my-agent\config.json
CONFIG_DIR = Path.home() / ".my-agent"
CONFIG_FILE = CONFIG_DIR / "config.json"

class Config(BaseModel):
    api_key: Optional[str] = None
    base_url: str = "https://api.moonshot.cn/v1"  # 新增字段
    model: str = "moonshot-v1-8k"
def load_config() -> Config:
    """从文件加载配置，如果不存在则创建默认的"""
    if not CONFIG_FILE.exists():
        return create_default_config()
    
    try:
        content = CONFIG_FILE.read_text(encoding="utf-8")
        return Config.model_validate_json(content)
    except Exception:
        # 如果文件损坏，返回默认配置（实际项目中可能需要报错提醒）
        return create_default_config()

def create_default_config() -> Config:
    """创建并保存默认配置"""
    config = Config()
    save_config(config)
    return config

def save_config(config: Config):
    """将配置保存到文件"""
    # 确保目录存在
    CONFIG_DIR.mkdir(parents=True, exist_ok=True)
    # 写入 JSON 文件
    CONFIG_FILE.write_text(config.model_dump_json(indent=2), encoding="utf-8")

# 测试一下
if __name__ == "__main__":
    cfg = load_config()
    print(f"配置已加载，当前模型: {cfg.model}")
    print(f"配置文件路径: {CONFIG_FILE}")