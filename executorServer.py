#
# Executor thread pool used for an echo server.
#
import socket
import argparse
import time
import concurrent.futures       # For ThreadPoolExecutor class.

# Get command line argument (the port number) using the argparse module.
parser = argparse.ArgumentParser( description='Executor (thread pool) echo server' )
parser.add_argument( '--port', type=int, default=8888, help='Listening port to bind to [8888]' )
args = parser.parse_args()

# Client handler: The function that is called for each new client connection.
def clientHandler( clientSock: socket.socket ) -> None:
    print( f"SERVER: Connection from client {clientSock.getsockname()}.")

    msg = clientSock.recv( 8192 )       # 8192 = maximum message size in bytes.
    if not msg:
        return

    time.sleep( 5 )                     # Uncomment to pause for 5 seconds.

    clientSock.send( msg )              # Echo the message back to the client.

# Run the thread pool server.
with socket.socket( socket.AF_INET, socket.SOCK_STREAM ) as server:
        
    # For quick rebinding when testing.
    server.setsockopt( socket.SOL_SOCKET, socket.SO_REUSEADDR, 1 )
 
    # Bind to the listening port.
    server.bind( ("localhost",args.port) )
    server.listen()

    # Initialise the thread pool.
    pool = concurrent.futures.ThreadPoolExecutor( 10 )      # Arg. is max. no. of threads.

    while True:
        conn, addr = server.accept()
        pool.submit( clientHandler, conn )

