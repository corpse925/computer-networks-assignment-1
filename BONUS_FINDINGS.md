# Bonus Investigation: Web Server Resource Exhaustion

## 1. Objective

The objective of this investigation was to examine the resource-management behavior of the supplied C++ web server and determine whether incomplete HTTP requests could consume server resources.

Testing was performed locally on Ubuntu Linux using Python 3 and the provided C++ web server.

## 2. Identified Weakness

The web server uses a thread-per-client architecture. Every accepted client connection creates a separate detached thread.

The relevant implementation is:

```cpp
std::thread(serve_client, std::move(client), root, who).detach();
```

The server does not implement an explicit maximum number of client threads.

Additionally, its request-reading function waits for incoming data for up to five seconds:

```cpp
if (!wait_readable(s, 5000)) return false;
```

Consequently, incomplete HTTP requests can occupy server threads while the server waits for the remaining request data.

## 3. Testing Methodology

A Python testing script named `slow_request_test.py` was developed.

The script:

1. Opens ten TCP connections to the local web server.
2. Sends incomplete HTTP request headers.
3. Keeps the connections open for eight seconds.
4. Closes all connections after the testing period.

The server's thread count was monitored using Linux process-inspection commands.

## 4. Experimental Results

The following measurements were obtained:

| Testing condition | Observed thread count |
|---|---:|
| Server idle | 1 |
| Ten incomplete HTTP connections | 11 |
| After closing connections | 1 |

The results demonstrate that each incomplete connection occupied an additional server thread during the test.

After the connections were closed, the server returned to its original thread count.

## 5. Additional Verification

Normal HTTP functionality was also verified.

- GET request: HTTP 200 OK.
- Unsupported POST request: HTTP 405 Method Not Allowed.
- Normal website access through Firefox: Successful.
- Local testing environment: Ubuntu Linux.

## 6. Technical Analysis

The absence of an explicit client-thread limit creates a potential resource-exhaustion weakness.

If a sufficiently large number of clients establish connections and keep their requests incomplete, the server may consume increasing amounts of memory and operating-system thread resources.

The implementation also lacks dedicated exception handling around thread creation.

If thread creation fails and throws `std::system_error`, the exception can reach the outer exception handler in `main()`, which terminates the server with a non-zero exit status.

This failure mechanism was identified through source-code analysis but was not experimentally reproduced.

## 7. Limitations

The investigation successfully demonstrated increased thread consumption using ten incomplete HTTP connections.

However, an actual server crash was not reproduced during testing.

Therefore, the results establish a potential denial-of-service weakness rather than a confirmed server crash.

## 8. Conclusion

The investigation demonstrated that incomplete HTTP requests can increase the number of active server threads and consume additional resources.

The experiment also identified the lack of an explicit connection limit as a weakness in the server's resource-management design.

Further testing under controlled resource constraints would be required to reproduce and document an actual server termination.

---

**Environment:** Ubuntu Linux  
**Language:** C++17 and Python 3  
**Testing target:** Local C++ HTTP server  
**Testing scope:** Localhost only
