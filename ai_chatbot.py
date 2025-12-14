import sys
from openai import OpenAI
import os

# ---------------------------
#  READ API KEY
# ---------------------------
# Either from environment variable OR from "key.txt"
api_key = os.getenv("OPENAI_API_KEY")

if not api_key:
    try:
        with open("key.txt", "r") as f:
            api_key = f.read().strip()
    except:
        print("⚠ No API Key found.")
        sys.exit(1)

client = OpenAI(api_key=api_key)

# ---------------------------
#  READ INPUT FROM C++
# ---------------------------
if len(sys.argv) < 2:
    print("⚠ No question received.")
    sys.exit(1)

user_message = sys.argv[1]

# ---------------------------
#  SEND MESSAGE TO MODEL
# ---------------------------
try:
    response = client.chat.completions.create(
        model="gpt-4o-mini",
        messages=[
            {"role": "system",
    "content": "You are Raven, a calm and helpful coding assistant. You respond simply, confidently and clearly. No emojis, no dramatic tone. Keep responses short and useful."
},
            {"role": "user", "content": user_message}
        ]
    )

    print(response.choices[0].message.content)

except Exception as e:
    print("⚠ Error:", e)


