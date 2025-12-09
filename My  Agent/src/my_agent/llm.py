from openai import OpenAI
from my_agent.config import Config
from my_agent.tools import TOOLS_SCHEMA  # <--- 导入工具说明书

class LLM:
    def __init__(self, config: Config):
        self.config = config
        self.client = OpenAI(
            api_key=config.api_key,
            base_url=config.base_url
        )

    def chat(self, messages: list) -> any:  # <--- 返回类型变了，因为可能返回工具调用请求
        try:
            response = self.client.chat.completions.create(
                model=self.config.model,
                messages=messages,
                temperature=0.3,
                tools=TOOLS_SCHEMA,  # <--- 关键：把工具传给 AI
                tool_choice="auto",  # 让 AI 自己决定用不用工具
            )
            return response.choices[0].message
        except Exception as e:
            # 如果出错，我们构造一个假的错误消息返回，防止程序崩溃
            print(f"❌ LLM Error: {e}")
            return None