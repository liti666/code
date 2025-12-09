import json
from prompt_toolkit import PromptSession
from prompt_toolkit.formatted_text import HTML
from my_agent.config import Config
from my_agent.session import Session
from my_agent.llm import LLM
from my_agent.tools import AVAILABLE_TOOLS
import typer

def run_repl(config: Config, session: Session):
    typer.echo(f"✨ 进入交互模式 (会话: {session.id[:8]}...)")
    typer.echo("💡 输入 'exit' 退出。")
    
    brain = LLM(config)
    prompt_session = PromptSession()
    
    while True:
        try:
            user_input = prompt_session.prompt(HTML(f"<b><style color='green'>MyAgent</style></b> > "))
            if not user_input.strip(): continue
            if user_input.lower() in ["exit", "quit"]: break
            
            # 1. 准备历史消息
            history = session.load_history()
            messages = [{"role": "system", "content": "你是一个全能助手，可以操作文件系统。"}] + history
            messages.append({"role": "user", "content": user_input})
            
            typer.echo("🤖 思考中...")
            response_msg = brain.chat(messages)
            
            if response_msg is None:
                typer.echo("⚠️ AI 未能响应，请重试。")
                continue

            # === 循环处理工具调用 ===
            while response_msg.tool_calls:
                # 🛠️ 修复核心：确保 content 永远不为空！
                # 如果 AI 没说话（content为None），我们就填入一个占位符
                safe_content = response_msg.content
                if not safe_content:
                    safe_content = "🔧 (正在调用工具...)"

                # 构造安全的消息对象存入历史
                assistant_msg_safe = {
                    "role": "assistant",
                    "content": safe_content,
                    "tool_calls": response_msg.tool_calls
                }
                messages.append(assistant_msg_safe)
                
                # 执行所有工具
                for tool_call in response_msg.tool_calls:
                    func_name = tool_call.function.name
                    try:
                        args = json.loads(tool_call.function.arguments)
                    except json.JSONDecodeError:
                        args = {}
                    
                    typer.echo(f"🔧 正在调用工具: {func_name} ...")
                    
                    if func_name in AVAILABLE_TOOLS:
                        function_to_call = AVAILABLE_TOOLS[func_name]
                        try:
                            function_response = function_to_call(**args)
                        except Exception as e:
                            function_response = f"执行工具出错: {e}"
                    else:
                        function_response = f"Error: 工具 {func_name} 未找到"
                    
                    # 把工具结果加入历史
                    messages.append({
                        "tool_call_id": tool_call.id,
                        "role": "tool",
                        "name": func_name,
                        "content": str(function_response),
                    })
                
                # 再次调用 AI
                response_msg = brain.chat(messages)
                if response_msg is None:
                    break

            # === 最终回复 ===
            if response_msg and response_msg.content:
                answer = response_msg.content
                typer.echo("\n" + str(answer) + "\n")
                
                session.save_message("user", user_input)
                session.save_message("assistant", str(answer))
            
        except KeyboardInterrupt:
            break
        except Exception as e:
            typer.echo(f"❌ 发生未知错误: {e}")