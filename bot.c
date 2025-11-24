/*
 Simple rule-based career guidance chatbot in C.
 Compile for console mode:
   gcc -o bot bot.c
 Run:
   ./bot
 The program reads lines from stdin and replies.

 CGI mode:
  - Compile and place the executable in your webserver cgi-bin directory, named bot.cgi
  - Ensure executable permissions (chmod +x bot.cgi)
  - The frontend expects a POST form field 'message' and will receive JSON {"reply":"..."}
  - This demo CGI does minimal parsing and is not production hardened.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// helper: lowercase copy
char *lowercpy(const char *s){
    char *r = malloc(strlen(s)+1);
    if(!r) return NULL;
    for(size_t i=0;i<strlen(s);++i) r[i]=tolower((unsigned char)s[i]);
    r[strlen(s)]=0;
    return r;
}

char *reply_for(const char *msg){
    char *low = lowercpy(msg);
    if(!low) return strdup("Internal error.");

    if (strstr(low, "intern") || strstr(low, "internship")) {
        free(low);
        return strdup("Landing a good internship is not only about applying everywhere—it’s about building a profile that companies find impossible to ignore.
Start by developing 2–3 solid projects in your field, write clean READMEs, and keep all your work public on GitHub. Create a polished one-page resume, highlight your achievements with measurable results, and tailor your resume for each company.
Internships also rely on timing—companies often hire earlier than students realize. If you want, I can help you create a personalized internship preparation roadmap");
    }
    if (strstr(low, "resume") || strstr(low, "cv")) {
        free(low);
        return strdup("A resume is your first impression—think of it as your personal advertisement. Keep it concise, ideally one page for students.
Focus on:

A clean header with your contact info

A short, impactful career summary

3–5 of your best projects with clear outcomes

Skills categorized into languages, frameworks, and tools

Internships or achievements
Use strong action verbs like developed, implemented, optimized.");
    }
    if (strstr(low, "skill") || strstr(low, "learn") || strstr(low, "language")) {
        free(low);
        return strdup("Building skills is not just about learning more— it is about learning the right things in the right order.
Start with fundamental programming concepts, then deepen your knowledge in one domain such as Web Development, Cybersecurity, Machine Learning, Cloud, or App Development.
Your goal is not only to learn, but to apply your skills through meaningful projects.");
    }
    if (strstr(low, "branch") || strstr(low, "major") || strstr(low, "degree")) {
        free(low);
        return strdup("Choose a branch you enjoy and can build projects in. Try small projects across areas (web, systems, security) to decide.Cybersecurity is one of the fastest-growing fields, and it’s perfect for curious minds who love solving puzzles.
To get started, build a strong foundation in:

Linux basics

Networking fundamentals

Python or Bash scripting

Web vulnerabilities & OWASP Top 10

Tools like Burp Suite, Nmap, Metasploit
Once you’re comfortable, contribute to bug bounties, capture-the-flag games, or open-source security tools");
    }
    if (strstr(low, "interview") || strstr(low, "placement") || strstr(low, "prep")) {
        free(low);
        return strdup("Interview prep: practice DSA for months, build explainable projects, do mock interviews, and prepare behavioral stories (STAR method).");
    }
    if (strstr(low, "project") || strstr(low, "portfolio")) {
        free(low);
        return strdup("Project ideas: portfolio website, a full-stack CRUD app, automation tool for students, or a small security tool. Ask for specifics.");
    }
    if (strstr(low, "hello") || strstr(low, "hi") || strstr(low, "help")) {
        free(low);
        return strdup("Hello there! I’m your AI-powered Career Mentor 😊
Ask me anything about internships, roadmaps, resumes, skills, career choices, project ideas, or interview prep—I’m here to guide you at every step.");
    }

    free(low);
    return strdup("I can help with internships, resumes, skills, project ideas, and interview prep. Ask me a specific question.");
}

// Console mode
void console_mode(){
    char line[1024];
    printf("Career Guidance Bot (console). Type 'quit' to exit.\n");
    while(1){
        printf("You: ");
        if(!fgets(line, sizeof(line), stdin)) break;
        // remove newline
        line[strcspn(line, "\r\n")] = 0;
        if(strlen(line)==0) continue;
        if(strcmp(line, "quit")==0) break;
        char *r = reply_for(line);
        printf("Bot: %s\n\n", r);
        free(r);
    }
}

// Minimal CGI: read POST body, parse 'message' field, respond JSON
void cgi_mode(){
    char *len_str = getenv("CONTENT_LENGTH");
    long len = 0;
    if(len_str) len = atol(len_str);
    char *buf = malloc(len+1);
    if(!buf){
        printf("Content-Type: application/json\r\n\r\n{\"reply\":\"internal error\"}");
        return;
    }
    if(len>0){
        if(fread(buf,1,len,stdin) != (size_t)len){
            free(buf);
            printf("Content-Type: application/json\r\n\r\n{\"reply\":\"read error\"}");
            return;
        }
    }
    buf[len]=0;

    // parse simple urlencoded body: message=...
    char *value = strstr(buf, "message=");
    char decoded[1024] = {0};
    if(value){
        value += strlen("message=");
        // decode %20 and + and simple %xx
        size_t di=0;
        for(size_t i=0; i<strlen(value) && di < sizeof(decoded)-1; ++i){
            if(value[i] == '+') decoded[di++] = ' ';
            else if(value[i] == '%' && i+2 < strlen(value)){
                char hex[3] = { value[i+1], value[i+2], 0 };
                int v;
                if(sscanf(hex, "%x", &v)==1){
                    decoded[di++] = (char)v;
                    i += 2;
                }
            } else decoded[di++] = value[i];
        }
        decoded[di]=0;
    } else {
        strcpy(decoded, "");
    }

    char *r = reply_for(decoded);
    // Output JSON
    printf("Content-Type: application/json\r\n\r\n{\"reply\":\"");
    // escape quotes and backslashes in r
    for(size_t i=0; i<strlen(r); ++i){
        char c = r[i];
        if(c=='\\' || c=='\"') { putchar('\\'); putchar(c); }
        else if(c=='"') { putchar('\"'); }
        else if(c=='\n') putchar(' ');
        else putchar(c);
    }
    printf("\"}");
    free(r);
    free(buf);
}

int main(int argc, char **argv){
    // If run under CGI, usually the GATEWAY_INTERFACE or REQUEST_METHOD env var is set
    if(getenv("REQUEST_METHOD") != NULL){
        cgi_mode();
        return 0;
    } else {
        console_mode();
        return 0;
    }
}
