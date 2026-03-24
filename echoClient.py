# Imports.
import time             # For sleep().
import socket           # For socket.socket.
import argparse         # To parse command line arguments.

# Get command line arguments using the argparse module.
parser = argparse.ArgumentParser( description='Echo client' )
parser.add_argument( 'message', type=str, help="Message to send to the server")
parser.add_argument( '--port', type=int, default=8888, help='Server listening port [8888]' )
parser.add_argument( '--host', type=str, default="localhost", help='Server hostname [localhost]' )
args = parser.parse_args()

# Send message to socket and print the response to stdout.
with socket.socket( socket.AF_INET, socket.SOCK_STREAM ) as sock:

    # Connect to server.
    sock.connect( (args.host,args.port) )

    # Send the message.
    print( f"CLIENT: Sending '{args.message}' as bytes." )
    sock.send( args.message.encode('utf-8') )

    # Receive the response from the server.
    response = sock.recv(args.port).decode('utf-8')
    print( f"CLIENT: Received '{response}' from server.")

    # Close the socket.
    print( "CLIENT: Closing socket." )
    sock.close()
