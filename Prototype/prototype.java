/*
           EmailRegistry
                 │
                 │ stores one prototype
                 ▼
        WelcomeEmail Prototype
                 │
      ------------------------
      │                      │
   clone()               clone()
      │                      │
      ▼                      ▼
   email1                email2
      │                      │
 setContent()          setContent()
      │                      │
      ▼                      ▼
 send()                 send()
 
*/

import java.util.*;
import java.lang.*;
import java.io.*;

interface EmailTemplate extends Cloneable{
    EmailTemplate clone(); // super.clone() is a shallow copy: fine here since String is immutable, deep-copy mutable fields (lists, objects)
    void setContent(String content);
    void send(String to);
}

class WelcomeEmail implements EmailTemplate{
    private String subject;
    private String content;
    
    public WelcomeEmail(){
        this.subject = "Welcome to LLD Learning Series";
        this.content = "Hi, Thanks for joining us!";
    }
    
    @Override
    public EmailTemplate clone(){
        try {
            return (WelcomeEmail) super.clone();
        } catch(CloneNotSupportedException e) {
            throw new RuntimeException("Clone failed: ", e);
        }
    }
    
    @Override
    public void setContent(String content){
        this.content = content;
    }
    
    @Override
    public void send(String to){
        System.out.println("Sending mail to " + to + " :[" + subject + "]:" + content);
    }
}

class EmailRegistry{
    private static final Map<String, EmailTemplate> templates = new HashMap<>();
    
    static{
        templates.put("Welcome", new WelcomeEmail());
    }
    
    public static EmailTemplate getTemplate(String type){
        EmailTemplate prototype = templates.get(type);
        if (prototype == null) {
            // templates.get() returns null for unknown keys, which used to throw a NullPointerException
            throw new IllegalArgumentException("Template not found: " + type);
        }
        return prototype.clone();
    }
}

class Main
{
	public static void main (String[] args) throws java.lang.Exception
	{
        EmailTemplate email1 = EmailRegistry.getTemplate("Welcome");
        email1.setContent("Welcome to the SDE Batch!");
        email1.send("nikhil@gmail.com");
        
        EmailTemplate email2 = EmailRegistry.getTemplate("Welcome");
        email2.setContent("Welcome to the Backend Batch!");
        email2.send("john@gmail.com");
	}
}
