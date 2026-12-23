 # pip install pyaudio

import pyttsx3 #pip install pyttsx3
import speech_recognition as sr #pip install speechRecognition
import datetime
import wikipedia #pip install wikipedia
import webbrowser
import os
import smtplib

# ====================================================================
# MAC AUDIO CONFIGURATION (FIXED FOR CLARITY, SPEED & VOLUME)
# ====================================================================
engine = pyttsx3.init('nsss')

# Bumps up speaking speed from sluggish default to a snappy, natural pace
engine.setProperty('rate', 225) 

# Forces internal software volume to maximum
engine.setProperty('volume', 1.0) 

# Loops through available Mac voices to use a crystal-clear premium voice
voices = engine.getProperty('voices')
for voice in voices:
    if "Samantha" in voice.name or "Daniel" in voice.name:
        engine.setProperty('voice', voice.id)
        break
else:
    # Fallback to default if premium voices aren't downloaded locally
    engine.setProperty('voice', voices[0].id)
# ====================================================================


def speak(audio):
    engine.say(audio)
    engine.runAndWait()


def wishMe():
    hour = int(datetime.datetime.now().hour)
    if hour>=0 and hour<12:
        speak("Good Morning!")
    elif hour>=12 and hour<18:
        speak("Good Afternoon!")   
    else:
        speak("Good Evening!")  

    speak("I am Jarvis Sir. Please tell me how may I help you")       

def takeCommand():
    r = sr.Recognizer()
    with sr.Microphone() as source:
        print("Listening...")
        r.pause_threshold = 1
        r.adjust_for_ambient_noise(source, duration=1) # Filters out room background hum
        audio = r.listen(source)

    try:
        print("Recognizing...")    
        query = r.recognize_google(audio, language='en-in')
        print(f"User said: {query}\n")

    except Exception as e:
        print("Say that again please...")  
        return "None"
    return query

def sendEmail(to, content):
    server = smtplib.SMTP('smtp.gmail.com', 587)
    server.ehlo()
    server.starttls()
    server.login('youremail@gmail.com', 'your-password')
    server.sendmail('youremail@gmail.com', to, content)
    server.close()

if __name__ == "__main__":
    wishMe()
    while True:
        query = takeCommand().lower()

        if 'wikipedia' in query:
            speak('Searching Wikipedia...')
            query = query.replace("wikipedia", "")
            results = wikipedia.summary(query, sentences=2)
            speak("According to Wikipedia")
            print(results)
            speak(results)

        elif 'open youtube' in query:
            webbrowser.open("https://youtube.com")

        elif 'open google' in query:
            webbrowser.open("https://google.com")

        elif 'open stackoverflow' in query:
            webbrowser.open("https://stackoverflow.com")   

        elif 'play music' in query:
            speak("Opening your music link on YouTube Music, Sir.")
            # Your custom requested link updated here
            yt_music_url = "https://music.youtube.com/watch?v=GeWnEyQRCUs&si=pC-j6ACbNuLul5yW" 
            webbrowser.open(yt_music_url)

        elif 'the time' in query:
            strTime = datetime.datetime.now().strftime("%H:%M:%S")    
            speak(f"Sir, the time is {strTime}")

        elif 'open code' in query:
            os.system("open -a 'Visual Studio Code'")

        elif 'email to harry' in query:
            try:
                speak("What should I say?")
                content = takeCommand()
                to = "manvendrapandey2020@gmail.com"    
                sendEmail(to, content)
                speak("Email has been sent!")
            except Exception as e:
                print(e)
                speak("Sorry my friend. I am not able to send this email")    
        elif query == "none":
            continue
        else:
            print("No query matched")