#include<iostream>
using namespace std;

class String
{
        char *p;
        public:
        String() //default constructor
        {
                //      p=NULL;
        }
        String(const char *s) //parameterized constructor
        {
                int i;
                for(i=0;s[i];i++);
                p=new char[i+1];
                for(i=0;s[i];i++)
                        p[i]=s[i];

                p[i]='\0';
        }

        String(const String &t) //copy constructor
        {
                int i;

                for(i=0;t.p[i];i++);
                p=new char[i+1];

                for(i=0;t.p[i];i++)
                        p[i]=t.p[i];

                p[i]='\0';

        }
        String & operator =(const String &t) //assignment operator
        {
                int i;
                for(i=0;t.p[i];i++);
                p=new char[i+1];

                for(i=0;t.p[i];i++)
                        p[i]=t.p[i];

                p[i]='\0';

                return *this;
        }

        String operator +(const String &t) //addition operator
        {
                String temp;
                int i,j,k;
                for(i=0;p[i];i++);
                for(j=0;t.p[j];j++);

                temp.p=new char[i+j+1];

                for(k=0;k<i;k++)
                        temp.p[k]=p[k];

                for(k=0;k<j;k++)
                        temp.p[k+i]=t.p[k];

                temp.p[i+j]='\0';

                return temp;
        }

        char& operator[](int i)
        {
                return p[i];
        }
        friend istream & operator >> (istream &,String &);
        friend ostream & operator << (ostream &,String &);

        bool operator >(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                        {
                                if(p[i]>t.p[i])
                                        return 1;
                                else
                                        return 0;
                        }
                }
                return 0;
        }


        bool operator <(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                        {
                                if(p[i]<t.p[i])
                                        return 1;
                                else
                                        return 0;
                        }
                }
                return 0;
        }


        bool operator >=(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                        {
                                if(p[i]>t.p[i])
                                        return 1;
                                else
                                        return 0;
                        }
                }
                return 1;
        }

        bool operator <=(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                        {
                                if(p[i]<t.p[i])
                                        return 1;
                                else
                                        return 0;
                        }
                }
                return 1;
        }

        bool operator !=(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                                return 1;
                }
                return 0;
        }

        bool operator ==(const String &t)
        {
                int i;
                for(i=0;p[i]||t.p[i];i++)
                {
                        if(p[i]!=t.p[i])
                                return 0;
                }
                return 1;
        }
        ~String()
        {
                delete []p;
        }

        void getstr(void)
        {
                cout<<p<<endl;
        }

        friend void str_cpy(String &,const String &);
        friend int str_len(const String &);
        friend void str_ncpy(String &,const String &,int);
        friend int str_cmp(const String &,const String &);
        friend int str_ncmp(const String &,const String &,int);
        friend void str_cat(String &,const String &);
        friend void str_ncat(String &,const String &,int);
        friend void str_rev(String &);
        friend void str_upr(String &);
        friend void str_lwr(String &);
        friend int str_chr(String &,char);
        friend int str_rchr(String &,char);
        friend int str_str(String &,char *);

};

istream & operator>>(istream &in,String &t)
{
        FILE *fp=fopen("data","w+");
        char ch;
        int i=0;
        while((ch=getchar())!='\n')
                fputc(ch,fp);
        fseek(fp,0,SEEK_END);
        t.p=new char[ftell(fp)+1];
        rewind(fp);
        while((ch=fgetc(fp))!=-1)
                t.p[i++]=ch;
        t.p[i]='\0';
        return in;
}

ostream & operator <<(ostream &out,String &t)
{
        cout<<t.p;
        return out;
}

//friend string functions
int str_len(const String &t)
{
        int i;
        for(i=0;t.p[i];i++);
        return i;
}

void str_cpy(String &t2,const String &t1)
{
        int i,j;
        j=str_len(t1);
        t2.p=new char[j+1];
        for(i=0;t1.p[i];i++)
                t2.p[i]=t1.p[i];

        t2.p[i]='\0';
}

void str_ncpy(String &t2,const String &t1,int n)
{
        int i;
        t2.p=new char[n+1];
        for(i=0;i<n;i++)
                t2.p[i]=t1.p[i];

        t2.p[i]='\0';

}

int str_cmp(const String &t1,const String &t2)
{
        int i;
        for(i=0;t1.p[i]||t2.p[i];i++)
        {
                if(t1.p[i]!=t2.p[i])
                {
                        if(t1.p[i]<t2.p[i])
                                return -1;
                        else if(t1.p[i]>t2.p[i])
                                return 1;
                }
        }
        return 0;
}

int str_ncmp(const String &t1,const String &t2,int n)
{
        int i;
        for(i=0;i<n;i++)
        {
                if(t1.p[i]!=t2.p[i])
                {
                        if(t1.p[i]<t2.p[i])
                                return -1;
                        else if(t1.p[i]>t2.p[i])
                                return 1;
                }
        }
        return 0;
}

void str_cat(String &t1,const String &t2)
{
        String temp;
        int i,j,k;
        i=str_len(t1);
        j=str_len(t2);
        temp.p=new char[i+j+1];

        for(k=0;t1.p[k];k++)
                temp.p[k]=t1.p[k];

        for(k=0;t2.p[k];k++)
                temp.p[k+i]=t2.p[k];

        temp.p[k+i]='\0';

        t1.p=new char[i+j+1];

        for(k=0;temp.p[k];k++)
                t1.p[k]=temp.p[k];

        t1.p[k]='\0';
}

void str_ncat(String &t1,const String &t2,int n)
{
        String temp;
        int i,k;
        i=str_len(t1);
        temp.p=new char[i+n+1];

        for(k=0;t1.p[k];k++)
                temp.p[k]=t1.p[k];

        for(k=0;k<n;k++)
                temp.p[k+i]=t2.p[k];

        temp.p[k+i]='\0';

        t1.p=new char[i+n+1];

        for(k=0;temp.p[k];k++)
                t1.p[k]=temp.p[k];

        t1.p[k]='\0';
}

void str_rev(String &t)
{
        int i,j;
        char ch;
        i=str_len(t);
        for(j=0,i=i-1;j<i;j++,i--)
        {
                ch=t.p[j];
                t.p[j]=t.p[i];
                t.p[i]=ch;
        }
}

void str_upr(String &t)
{
        int i;
        for(i=0;t.p[i];i++)
        {
                if(t.p[i]>='a' && t.p[i]<='z')
                        t.p[i]^=32;
        }
}

void str_lwr(String &t)
{
        int i;
        for(i=0;t.p[i];i++)
        {
                if(t.p[i]>='A' && t.p[i]<='Z')
                        t.p[i]^=32;
        }
}

int str_chr(String &t,char ch)
{
        int i;
        for(i=0;t.p[i];i++)
        {
                if(t.p[i]==ch)
                        return 1;
        }
        return 0;
}

int str_rchr(String &t,char ch)
{
        int i;
        i=str_len(t);
        for(i=i-1;i>=0;i--)
        {
                if(t.p[i]==ch)
                        return 1;
        }
        return 0;
}

int str_str(String &t,char *q)
{
        int len,i,c=0,j;
        for(len=0;q[len];len++);
        for(i=0,j=0;t.p[i];i++)
        {
                if(t.p[i]==q[j])
                {
                        c++;
                        j++;
                }
                else
                {
                        c=0;
                        j=0;
                }
                if(len==c)
                        return 1;
        }
        return 0;
}

int main()
{
        cout<<"Parameterized Constructor"<<endl;
        String s1("india"); //para const
        s1.getstr();
        cout<<"======================================="<<endl;

        cout<<"Copy Constructor"<<endl;
        String s2(s1); //copy const
        s2.getstr();
        cout<<"======================================="<<endl;

        cout<<"Concatenotion"<<endl;
        String s4,s5,s6;
        cout<<"Enter strings to concat"<<endl;
        s6=s4+s5; //addition operator and assignment operator
        s6.getstr();
        cout<<"======================================="<<endl;

        cout<<"Subscript operator[]"<<endl;
        s6.getstr();
        cout<<"Enter index to get char for above string"<<endl;
        //      int i;
        //cin>>i;
        cout<<s6[3]<<endl;
        cout<<"======================================="<<endl;
        cout<<"Extarction(>>) and insertion  operator(<<)"<<endl;
        String s7,s8;
        cout<<"Enter string "<<endl;
        cin>>s7;   //extraction >>
        cout<<s7<<endl;  //insertion <<
        cout<<"======================================="<<endl;

        cout<<"Enter strings to find greater >"<<endl;
        cin>>s7>>s8;
        cout<< (s7>s8) <<endl; //greater than(>)
        cout<<"======================================="<<endl;

        cout<<"Enter strings to find lesser <"<<endl;
        cin>>s7>>s8;
        cout<< (s7<s8) <<endl; //lessthan (<)
        cout<<"======================================="<<endl;

        cout<<"Enter strings to find greater or equalsto >="<<endl;
        cin>>s7>>s8;
        cout<<(s7>=s8)<<endl; //>=
        cout<<"======================================="<<endl;

        cout<<"Enter strings to find lesser or equalsto <="<<endl;
        cin>>s7>>s8;
        cout<<(s7<=s8)<<endl; //<=
        cout<<"======================================="<<endl;

        cout<<"Enter the strings to check !="<<endl;
        cin>>s7>>s8;
        cout<<(s7!=s8)<<endl;
        cout<<"======================================="<<endl;

        cout<<"Enter the strings to check =="<<endl;
        cin>>s7>>s8;
        cout<<(s7==s8)<<endl;
        cout<<"============================================="<<endl;
        String v1,v2;
        cout<<"Enter the string to copy into another string"<<endl;
        cin>>v1;
        str_cpy(v2,v1);
        v2.getstr();

        cout<<"============================================="<<endl;
        cout<<"str_ncpy function of 3 index"<<endl;
        str_ncpy(v2,v1,3);
        v2.getstr();
        cout<<"============================================="<<endl;

        String v3,v4;
        cout<<"Enter the strings to compare"<<endl;
        cin>>v3>>v4;
        int a=str_cmp(v3,v4);
        if(a==1)
                cout<<"string1 is greater"<<endl;
        else if(a==-1)
        cout<<"string1 is lesser"<<endl;
        else
                cout<<"strings are equal"<<endl;
        cout<<"============================================="<<endl;

        String v5,v6;
        int n;
        cout<<"Enter strings to compare"<<endl;
        cin>>v5>>v6;
        cout<<"Enter n to cmp"<<endl;
        cin>>n;
        a=str_ncmp(v5,v6,n);
        if(a==1)
                cout<<"string1 is greater"<<endl;
        else if(a==-1)
        cout<<"string1 is lesser"<<endl;
        else
                cout<<"strings are equal"<<endl;
        cout<<"============================================="<<endl;

                String v7,v8;
        cout<<"Enter strings to concat"<<endl;
        cin>>v7>>v8;
        str_cat(v7,v8);
        v7.getstr();
        cout<<"============================================="<<endl;

                String v9,v10;
        int b;
                cout<<"Enter the strings to concat"<<endl;
        cin>>v9>>v10;
        cout<<"Enter n value to concat"<<endl;
        cin>>b;
        str_ncat(v9,v10,b);
        v9.getstr();

        cout<<"============================================="<<endl;
                String v11;
        cout<<"Enter string to reverse"<<endl;
        cin>>v11;
        str_rev(v11);
        v11.getstr();
        cout<<"============================================="<<endl;

                String v12;
        cout<<"Enter string to convert into uppercase"<<endl;;
        cin>>v12;
        str_upr(v12);
        v12.getstr();
        cout<<"============================================="<<endl;

                String v13;
        cout<<"Enter string to convert into lowercase"<<endl;
        cin>>v13;
        str_lwr(v13);
        v13.getstr();
        cout<<"============================================="<<endl;

                String v14;
        char ch1;
        cout<<"Enter string "<<endl;
        cin>> v14;
        cout<<"Enter char to search(strchr)"<<endl;
        cin>> ch1;
        if(str_chr(v14,ch1))
                cout<<ch1<<" is present"<<endl;
        else
                cout<<ch1<<" is not present"<<endl;
        cout<<"============================================="<<endl;

                String v15;
        char ch2;
        cout<<"Enter string "<<endl;
        cin>> v15;
        cout<<"Enter char to search(strrchr)"<<endl;
        cin>> ch2;
        if(str_rchr(v15,ch2))
                cout<<ch2<<" is present"<<endl;
        else
                cout<<ch2<<" is not present"<<endl;
        cout<<"============================================="<<endl;

                String v16;
        char p[20];
        cout<<"Enter main-string"<<endl;
        cin>>v16;
        cout<<"Enter sub-string to find"<<endl;
        cin>>p;
        if(str_str(v16,p))
                cout<<"sub-string is present"<<endl;
        else
                cout<<"sub-string is not present"<<endl;
}