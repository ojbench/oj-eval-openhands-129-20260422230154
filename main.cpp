#include <bits/stdc++.h>
using namespace std;

struct Value {
    // 0=int, 1=string
    bool is_int;
    long long iv;
    string sv;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if(!(cin>>n)) return 0;
    string cmd;

    // scopes: vector of unordered_map<string, Value>
    vector<unordered_map<string, Value>> scopes;
    scopes.emplace_back(); // global scope

    auto find_var = [&](const string &name) -> pair<int, Value*> {
        for(int i=(int)scopes.size()-1;i>=0;--i){
            auto it = scopes[i].find(name);
            if(it!=scopes[i].end()) return {i, &it->second};
        }
        return {-1, nullptr};
    };

    string token;
    string line;
    // We'll parse per command by reading tokens carefully, for string literals we need getline

    auto read_string_literal = [&](string &out)->bool{
        // current next char in stream may start with a token beginning with '"'
        // We'll read the next token including spaces until ending '"'
        out.clear();
        char c;
        if(!cin.get(c)) return false;
        // c should be '"'
        if(c!='\"') return false;
        // read until closing quote
        string tmp;
        while(cin.get(c)){
            if(c=='\"') break;
            tmp.push_back(c);
        }
        out = tmp;
        return true;
    };

    for(int i=0;i<n;i++){
        if(!(cin>>cmd)) return 0;
        bool invalid=false;
        if(cmd=="Indent"){
            scopes.emplace_back();
        }else if(cmd=="Dedent"){
            if(scopes.size()<=1){
                invalid=true;
            }else{
                scopes.pop_back();
            }
        }else if(cmd=="Declare"){
            string type,name;
            if(!(cin>>type>>name)) { invalid=true; }
            else{
                if(type=="int"){
                    long long val; if(!(cin>>val)) invalid=true; else{
                        // declare in current scope even if name exists in inner? we are at current.
                        Value v; v.is_int=true; v.iv=val; v.sv.clear();
                        scopes.back()[name]=v;
                    }
                }else if(type=="string"){
                    // next is a string literal starting with '"'
                    // consume whitespace before next char
                    cin>>ws;
                    string content;
                    if(!cin.good()) invalid=true;
                    else{
                        char c=cin.peek();
                        if(c!='\"') invalid=true;
                        else{
                            // consume opening quote
                            cin.get();
                            string tmp;
                            while(true){
                                int ch=cin.get();
                                if(ch==EOF){ invalid=true; break; }
                                if(ch=='\"') break; // closing
                                tmp.push_back((char)ch);
                            }
                            if(!invalid){
                                Value v; v.is_int=false; v.iv=0; v.sv=tmp;
                                scopes.back()[name]=v;
                            }
                        }
                    }
                }else{
                    invalid=true;
                }
            }
        }else if(cmd=="Add"){
            string res,a,b; cin>>res>>a>>b;
            auto ra=find_var(res); auto aa=find_var(a); auto bb=find_var(b);
            if(!ra.second||!aa.second||!bb.second){ invalid=true; }
            else if(ra.second->is_int!=aa.second->is_int || ra.second->is_int!=bb.second->is_int){ invalid=true; }
            else{
                if(ra.second->is_int){
                    ra.second->iv = aa.second->iv + bb.second->iv;
                }else{
                    ra.second->sv = aa.second->sv + bb.second->sv;
                }
            }
        }else if(cmd=="SelfAdd"){
            string name; cin>>name;
            auto pv=find_var(name);
            if(!pv.second){ invalid=true; }
            else{
                if(pv.second->is_int){
                    long long delta; if(!(cin>>delta)) invalid=true; else pv.second->iv += delta;
                }else{
                    // expect string literal
                    cin>>ws; char c=cin.peek(); if(c!='\"') invalid=true; else{
                        cin.get(); string tmp; int ch; while((ch=cin.get())!=EOF){ if(ch=='\"') break; tmp.push_back((char)ch);} if(ch==EOF) invalid=true; else pv.second->sv += tmp;
                    }
                }
            }
        }else if(cmd=="Print"){
            string name; cin>>name; auto pv=find_var(name);
            if(!pv.second){ invalid=true; }
            else{
                cout<<name<<":";
                if(pv.second->is_int) cout<<pv.second->iv; else cout<<pv.second->sv;
                cout<<"\n";
            }
        }else{
            invalid=true;
        }

        if(invalid){
            cout<<"Invalid operation\n";
            // consume rest of line tokens carefully? Inputs are well-formed per counts; we already read expected tokens.
        }
    }
    return 0;
}
