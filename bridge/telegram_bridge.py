import socket
from telegram.ext import Updater, MessageHandler, Filters, CommandHandler
import threading

BOT_TOKEN = "8329834698:AAE4mFyH7gTLoWNo5KD8jJP_vTJdSI-U8mQ"
SERVER_IP = "127.0.0.1"
SERVER_PORT = 8080

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((SERVER_IP, SERVER_PORT))

current_chat_id = None

def start(update, context):
    global current_chat_id
    current_chat_id = update.message.chat_id
    update.message.reply_text("Connected! Start chatting.")

def handle_message(update, context):
    global sock
    user = update.message.from_user.first_name
    text = update.message.text
    msg = f"[{user}] {text}\n"
    sock.sendall(msg.encode())

def listen_server(bot):
    global sock, current_chat_id
    while True:
        data = sock.recv(1024)
        if not data:
            continue
        if current_chat_id:
            bot.send_message(chat_id=current_chat_id, text=data.decode())

def main():
    updater = Updater(BOT_TOKEN, use_context=True)
    dp = updater.dispatcher

    dp.add_handler(CommandHandler("start", start))
    dp.add_handler(MessageHandler(Filters.text & ~Filters.command, handle_message))

    threading.Thread(target=listen_server, args=(updater.bot,), daemon=True).start()

    print("Bot is running...")
    updater.start_polling()
    updater.idle()

if __name__ == "__main__":
    main()
