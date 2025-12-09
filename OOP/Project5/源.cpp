	//哈夫曼树的构建
	#include <iostream>
	#include <string>
	using namespace std;
	class CharSet {
	public:
	    string data;
		int n;
		float weight;
	public:
		CharSet() :n(0),data(nullptr), weight(0) {}//默认构造函数,初始化
		void input(){
			cout<<"请输入字符集的大小: ";
			cin>>n;
			if (n<=0) {
				cout<<"输入错误！"<<endl;
				return;
			}
			data=new char[n];
			weight=new float[n];
			cout<<"请输入字符及其权值（用空格分隔）: ";
			for(int i=0;i<n;i++){
				cin>>data[i]>>weight[i];
			}
		}
		void output(){
			for(int i=0;i<n;i++)
			cout<<"字符: "<<data[i]<<" 权值: "<<weight[i]<<endl;
		
		}
		bool isLeaf() {
			return (left == nullptr && right == nullptr);
		}

	};
	int main(){ 
		CharSet node;  // 创建huffmanNode类的实例对象
		node.input();      // 通过对象调用input函数
		node.output();     // 通过对象调用output函数
		return 0;
	}
	/*a 0.1 b 0.2 c 0.3 d 0.4*/