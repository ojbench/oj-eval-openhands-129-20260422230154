#include <bits/stdc++.h>
using namespace std;

struct Value {
    bool is_int;
    long long iv;
    string sv;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; if(!(cin>>n)) return 0;

    // Maintain a stack of scopes and a global map from name to a stack of values
    vector<unordered_set<string>> scope_declared; // names declared at each scope level
    scope_declared.emplace_back(); // global scope
    unordered_map<string, vector<Value>> stacks; // name -> stack of Values (top is current)

    auto has_var = [&](const string& name)->bool{
        auto it = stacks.find(name);
        return it!=stacks.end() && !it->second.empty();
    };

    auto top_var = [&](const string& name)->Value*{
        auto it = stacks.find(name);
        if(it==stacks.end() || it->second.empty()) return nullptr;
        return &it->second.back();
    };

    string cmd;
    for(int i=0;i<n;i++){
        if(!(cin>>cmd)) return 0;
        bool invalid=false;
        if(cmd=="Indent"){
            scope_declared.emplace_back();
        }else if(cmd=="Dedent"){
            if(scope_declared.size()<=1){
                invalid=true;
            }else{
                // pop all names declared in current scope
                for(const auto& name: scope_declared.back()){
                    auto it = stacks.find(name);
                    if(it!=stacks.end() && !it->second.empty()){
                        it->second.pop_back();
                        if(it->second.empty()) stacks.erase(it);
                    }
                }
                scope_declared.pop_back();
            }
        }else if(cmd=="Declare"){
            string type,name; if(!(cin>>type>>name)) { invalid=true; }
            else{
                // cannot redeclare in the same scope
                if(scope_declared.back().count(name)){
                    invalid=true;
                }else if(type=="int"){
                    long long val; if(!(cin>>val)) invalid=true; else{
                        Value v; v.is_int=true; v.iv=val; v.sv.clear();
                        stacks[name].push_back(v);
                        scope_declared.back().insert(name);
                    }
                }else if(type=="string"){
                    cin>>ws; if(!cin.good()) invalid=true; else{
                        if(cin.peek()!='"') invalid=true; else{
                            cin.get(); string tmp; int ch;
                            while((ch=cin.get())!=EOF){ if(ch=='"') break; tmp.push_back((char)ch);} 
                            if(ch==EOF) invalid=true; else{
                                Value v; v.is_int=false; v.iv=0; v.sv=tmp;
                                stacks[name].push_back(v);
                                scope_declared.back().insert(name);
                            }
                        }
                    }
                }else{
                    invalid=true;
                }
            }
        }else if(cmd=="Add"){
            string res,a,b; cin>>res>>a>>b;
            Value* vr = top_var(res); Value* va = top_var(a); Value* vb = top_var(b);
            if(!vr || !va || !vb) invalid=true;
            else if(vr->is_int!=va->is_int || vr->is_int!=vb->is_int) invalid=true;
            else{
                if(vr->is_int) vr->iv = va->iv + vb->iv;
                else vr->sv = va->sv + vb->sv;
            }
        }else if(cmd=="SelfAdd"){
            string name; cin>>name; Value* v = top_var(name);
            if(!v) invalid=true; else{
                if(v->is_int){
                    long long delta; if(!(cin>>delta)) invalid=true; else v->iv += delta;
                }else{
                    cin>>ws; if(cin.peek()!='"') invalid=true; else{
                        cin.get(); string tmp; int ch; while((ch=cin.get())!=EOF){ if(ch=='"') break; tmp.push_back((char)ch);} if(ch==EOF) invalid=true; else v->sv += tmp;
                    }
                }
            }
        }else if(cmd=="Print"){
            string name; cin>>name; Value* v = top_var(name);
            if(!v) invalid=true; else{
                cout<<name<<":";
                if(v->is_int) cout<<v->iv; else cout<<v->sv;
                cout<<"\n";
            }
        }else{
            invalid=true;
        }
        if(invalid){
            cout<<"Invalid operation\n";
            if(cin.fail()) cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return 0;
}
