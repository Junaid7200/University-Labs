import 'package:flutter/material.dart';
import 'package:lab_14/home.dart';
import 'main.dart';
import 'package:firebase_core/firebase_core.dart';
import 'package:firebase_auth/firebase_auth.dart';
import 'package:font_awesome_flutter/font_awesome_flutter.dart';


final ThemeData myTheme = ThemeData(
  appBarTheme: AppBarTheme(
    backgroundColor: Color(0xFF2196f3),
    foregroundColor: Colors.white,
  ),
);

class Signup extends StatefulWidget {
  const Signup({super.key});
  State<Signup> createState() => _SignupState();
}

class _SignupState extends State<Signup> {
  final TextEditingController emailController = TextEditingController();
  final TextEditingController passwordController = TextEditingController();
  String error = '';

  Future<void> signup() async {
    final email = emailController.text;
    final password = passwordController.text;
    try {
      await FirebaseAuth.instance.createUserWithEmailAndPassword(
        email: email,
        password: password,
      );
      Navigator.push(
        context,
        MaterialPageRoute(
          builder: (context) => MyApp(),
        ),
      );
    } on FirebaseAuthException catch (e) {
      setState(() {error = e.message ?? 'An unknown error occurred';});
      print('Signup failed: $e');
    } catch (e) {
      print('An error occurred: $e');
    }
  }


  Future<void> loginWithGithub() async {
    try {
    final UserCredential userCredential = await FirebaseAuth.instance.signInWithPopup(GithubAuthProvider());
    // print('Logged in with GitHub: ${userCredential.user?.email}');
    print("====================================");
    // print(userCredential);
    print("====================================");
    print(userCredential.user?.displayName);
    Navigator.push(
      context,
      MaterialPageRoute(
        builder: (context) => HomePage(email: userCredential.user?.email ?? ''),
      ),
    );
    } catch (e) {
      print('GitHub login failed: $e');
    }
  }

  @override
  Widget build(BuildContext context) {
    print("Firebase initialized: ${Firebase.app().name}");
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      theme: myTheme,
      home: Scaffold(
        appBar: AppBar(title: Text("Signup"), centerTitle: true),
        body: Padding(
          padding: const EdgeInsets.all(32.0),
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              TextField(
                controller: emailController,
                decoration: InputDecoration(
                  labelText: "Email",
                  hintText: "Enter your email",
                ),
              ),
              TextField(
                controller: passwordController,
                decoration: InputDecoration(
                  labelText: "Password",
                  hintText: "Enter your password",
                ),
                obscureText: true,
              ),
              SizedBox(height: 20),
              ElevatedButton(
                onPressed: () {
                  signup();
                },
                style: ElevatedButton.styleFrom(
                  backgroundColor: Color(0xFF2196f3),
                  foregroundColor: Colors.white,
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(8.0),
                  )
                ),
                child: Text("Sign Up"),
              ),
              Align(
                alignment: Alignment.center,
                child: Row(
                  mainAxisAlignment: MainAxisAlignment.center,
                  children: [
                    Text("Already have an account?"),
                    TextButton(
                      onPressed: () {
                        Navigator.push(
                          context,
                          MaterialPageRoute(
                            builder: (context) => MyApp(),
                                
                          ),
                        );
                      },
                      child: Text("login"),
                    ),
                  ],
                ),
              ),
              if (error != '') ...[
                SizedBox(height: 20),
                Text(
                  error,
                  style: TextStyle(color: Colors.red),
                ),
              ],
              ElevatedButton.icon(
                onPressed: () {
                  loginWithGithub();
                },
                label: Text("Continue with Github"),
                icon: FaIcon(FontAwesomeIcons.github),
                style: ElevatedButton.styleFrom(
                  backgroundColor: Colors.grey[800],
                  foregroundColor: Colors.white,
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(8.0),
                  )
                ),
              )
            ],
          ),
        ),
      ),
    );
  }
}
