import typer
from rich.prompt import Prompt
from my_agent.config import load_config, save_config

def run_setup():
    """交互式设置向导"""
    typer.echo("🚀 正在初始化 My Agent 配置...")
    
    config = load_config()
    
    # 获取 API Key
    typer.echo("\n请输入你的 Moonshot AI (Kimi) API Key。")
    typer.echo("如果没有，请访问 https://platform.moonshot.cn/console/api-keys 获取。")
    
    # 使用 Prompt.ask 可以安全地获取输入（password=True 会隐藏输入内容）
    api_key = Prompt.ask("API Key", password=True)
    
    if api_key:
        config.api_key = api_key
        # 默认使用 Moonshot 的 Base URL
        config.base_url = "https://api.moonshot.cn/v1"
        save_config(config)
        typer.echo("✅ 配置已保存！")
    else:
        typer.echo("❌ 未输入 API Key，配置未更改。")