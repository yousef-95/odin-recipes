import socket, re, random,sys
from pathlib import Path


def open_server():
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind(("127.0.0.1", 55001))
    server.listen(1)

    return server, server.getsockname()[1]


def create_file(filename):
    files = [f.name for f in Path(".").glob("*.txt") if not f.name.startswith("search_challenge")]   
    if len(files) > 0:
        return files[0]
    f=open(filename)
    content = f.read() 
    f.close() 
    fn = str(random.randint(10000,50000))+'.txt'
    with open(fn,'w') as f: 
        f.write(content) 
    f.close()
    return fn 

def pick_challenge():
    search_strings = (
            "#a'",
            "7to-",
            "9sun2",
            "$glow^",
            "!x?",
            "+go_",
            "0map|",
            "[node<",
            "=q5",
            "3up%",
            "8key&",
            "6data`",
            "]z*",
            ",on;",
            "{fox}",
            "1byte(",
            "@m~",
            "/at4",
            '>net"',
            ")code."
        )
    return random.choice(search_strings)

def handle_client(conn):
    filename = 'search_challenge_unique.txt'
    fn = create_file(filename)
    picked = pick_challenge()

    with conn.makefile("rb") as stream:
        while True:
            data = stream.readline().decode().strip()

            if not data:
                break

            #print(data)

            if data.upper() == 'BYE':
                print('Terminating')
                conn.sendall(b'DONE\n')
                break

            elif data.upper() == 'HELLO':
                message = f"{fn} {len(picked)}:{picked[0]}:{picked[-1]}\n"

            elif data.upper().startswith('STR:'):
                resp = data.split(':', 1)[1]

                if picked[1:-1] == resp:
                    print("Client passes.")
                    message = "PASS\n"
                    conn.sendall(message.encode())
                    break
                else:
                    message = "FAIL\n"

            else:
                message = "INVALID\n"

            conn.sendall(message.encode())
    
import socket
import time

def serve_client():
    server, port = open_server()
    print(f"Listening on port {port}")

    deadline = time.monotonic() + 30

    try:
        while time.monotonic() < deadline:
            remaining = deadline - time.monotonic()
            server.settimeout(min(15, remaining))

            try:
                conn, addr = server.accept()
                print(f"Connected: {addr}")

                with conn:
                    remaining = deadline - time.monotonic()
                    if remaining <= 0:
                        break

                    conn.settimeout(min(10, remaining))
                    handle_client(conn)
                    return 

            except socket.timeout:
                print("Connection or client timed out")

    finally:
        server.close()
        print("Server closed.")

serve_client()