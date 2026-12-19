// @author : Ahmad Odeh
// @about  : tinywm rewritten in nullC so i can test x11 and c interop :D, it works in my machine so it should works in urs
// @note   : the test was in void linux
// to run tinywm.nc just 'nullc tinywm.nc -lX11' and it should works fine
// SAFETY FIRST: USE "Xephyr" TO TEST IT, OR IT WILL MESS UP WITH YOUR CURRENT WINDOW MANAGER (I HAVE LEARNED IN THE HARD WAY)



import "X11/Xlib.h";

i32 MAX(i32 a, i32 b) {
        if (a > b) return a;
        else return b;
}

i32 main() {
	
    Display! dpy := XOpenDisplay(0x0) ?? return 1;      // connects to x server
    Window root := DefaultRootWindow(dpy);  	        // get root window

   XGrabKey(dpy,(i32) XKeysymToKeycode(dpy, XStringToKeysym("F1")), Mod1Mask, root,
            True, GrabModeAsync, GrabModeAsync);
    XGrabButton(dpy, 1, Mod1Mask, root, True, ButtonPressMask, GrabModeAsync,
            GrabModeAsync, None, None);
    XGrabButton(dpy, 3, Mod1Mask, root, True, ButtonPressMask, GrabModeAsync,
            GrabModeAsync, None, None); 

    
    XEvent ev;
    XWindowAttributes attr;
    XButtonEvent start;
    for (;;) {
        XNextEvent(dpy,&ev);
        if(ev.type == KeyPress && ev.xkey.subwindow != None)
            XRaiseWindow(dpy, ev.xkey.subwindow);
        else if(ev.type == ButtonPress && ev.xbutton.subwindow != None)
        {
            XGrabPointer(dpy, ev.xbutton.subwindow, True,
                    PointerMotionMask|ButtonReleaseMask, GrabModeAsync,
                    GrabModeAsync, None, None, CurrentTime);
            XGetWindowAttributes(dpy, ev.xbutton.subwindow, &attr);
            start := ev.xbutton;
        }
        else if(ev.type == MotionNotify)
        {
            i32 xdiff; i32 ydiff;
            while(XCheckTypedEvent(dpy, MotionNotify, &ev));
            xdiff := ev.xbutton.x_root - start.x_root;
            ydiff := ev.xbutton.y_root - start.y_root;

            i32 tempx := 0;
            i32 tempy := 0;

            if (start.button == 1) {
                tempx := xdiff;
                tempy := ydiff;
            }

            i32 tempw := 0;
            i32 temph := 0;

            if (start.button == 3) {
                tempw := xdiff;
                temph := ydiff;
            }

            XMoveResizeWindow(dpy, ev.xmotion.window,
                attr.x + tempx,
                attr.y + tempy,
                (u32)MAX(1, (attr.width + tempw)),
                (u32)MAX(1, (attr.height + temph)));
        }
        else if(ev.type == ButtonRelease)
            XUngrabPointer(dpy, CurrentTime);
    }
	
}
