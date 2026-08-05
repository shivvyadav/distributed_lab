# Lab 3 — Remote Method Invocation (Add Two Numbers)

## 1. Title
Remote Method Invocation to Add Two Numbers

## 2. Objective
To implement Java RMI for adding two numbers on a remote object.

## 3. Theory
Java RMI lets one program call a method on an object that runs in another Java process. The remote interface defines the available methods. The server creates the object and registers it. The client looks up the object and calls the method as if it were local. RMI hides the network details behind a normal method call.

### 3.1 Remote Method Invocation
RMI is a Java mechanism for calling methods on objects that run in another JVM. The programmer writes a normal method call, while RMI handles the network transfer in the background.

### 3.2 Remote interface
The remote interface lists the methods that can be called from another machine. In this lab, it declares the add method, which takes two integers and returns their sum.

### 3.3 Server side
The server implements the remote interface and creates the Addition object. It then registers that object in the RMI registry so that clients can find and use it.

### 3.4 Client side
After starting, the client asks the user to enter two integers. It looks up the remote object from the registry using its name, calls `add` with the entered numbers, and receives the result returned by the server.

## 4. Observation
After starting the server, the RMI registry started on port 1099 and the Addition object was registered as `ABC`. The client looked up the remote object and called `add` with inputs 9 and 10. The server logged the request and returned 19. The client received 19, which is the correct sum.

## 5. Conclusion
The lab showed that RMI can perform remote computation without writing low-level socket code.
