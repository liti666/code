import typer
from pathlib import Path
from my_agent.config import load_config
from my_agent.session import Session
from my_agent.setup import run_setup
from my_agent.llm import LLM
from my_agent.repl import run_repl

# 创建 Typer 应用
cli = typer.Typer(
    help="My Agent: A CLI AI assistant built from scratch.",
    add_completion=False
)

@cli.command()
def setup():
    """
    配置 API Key 和其他选项。
    """
    run_setup()

# 注意：我们将原来的 main 改为了 callback，并开启 invoke_without_command
# 这样做的效果是：
# 1. 如果你输入 'my-agent setup' -> 执行 setup 命令
# 2. 如果你输入 'my-agent' (不带子命令) -> 执行下面的 main 函数
@cli.callback(invoke_without_command=True)
def main(
    ctx: typer.Context,
    verbose: bool = typer.Option(False, "--verbose", "-v", help="显示详细日志"),
    new_session: bool = typer.Option(False, "--new", "-n", help="强制开启新会话"),
    query: str = typer.Option(None, "--query", "-q", help="直接向 Agent 提问"),
):
    """
    My Agent 的主入口。
    直接运行 'my-agent' 即可启动。
    """
    # 如果用户执行了子命令（比如 setup），则不执行下面的逻辑，直接跳过
    if ctx.invoked_subcommand is not None:
        return

    config = load_config()
    current_dir = Path.cwd()

    # --- 会话管理逻辑 ---
    session = None
    if not new_session:
        session = Session.continue_from_workdir(current_dir)
    
    if session:
        typer.echo(f"🔄 恢复会话: {session.id}")
    else:
        session = Session.create(current_dir)
        typer.echo(f"✨ 创建新会话: {session.id}")
        
    if verbose:
        typer.echo(f"📂 工作目录: {session.work_dir}")
    
    # --- 核心逻辑 ---
    if not config.api_key:
        typer.echo("⚠️  警告: 未配置 API Key。")
        typer.echo("👉 请运行: uv run my-agent setup")
        return

    if query:
        typer.echo(f"🤖 正在思考: {query} ...")
        brain = LLM(config)
        answer = brain.chat(query)
        typer.echo("\n" + "="*20 + " AI 回复 " + "="*20 + "\n")
        typer.echo(answer)
        typer.echo("\n" + "="*50)
    else:
        typer.echo("Hello! 我已准备就绪。")
        typer.echo("目前我支持单次提问: uv run my-agent -q '你好'")
        typer.echo("或者运行设置: uv run my-agent setup")
    if query:
        # 单次提问模式 (需要稍微改一下适应新的 LLM.chat 接口)
        typer.echo(f"🤖 正在思考: {query} ...")
        brain = LLM(config)
        # 构造一个临时的消息列表
        messages = [
            {"role": "system", "content": "你是一个有用的 AI 助手。"},
            {"role": "user", "content": query}
        ]
        answer = brain.chat(messages)
        typer.echo("\n" + "="*20 + " AI 回复 " + "="*20 + "\n")
        typer.echo(answer)
    else:
        # === 启动交互模式 ===
        run_repl(config, session)

if __name__ == "__main__":
    cli()