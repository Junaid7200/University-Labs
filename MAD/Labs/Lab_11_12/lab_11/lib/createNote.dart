import 'package:flutter/material.dart';
import 'main.dart';


class CreateNote extends StatefulWidget {
  const CreateNote({super.key});
  @override
  State<CreateNote> createState() => _CreateNoteState();
}

class _CreateNoteState extends State<CreateNote> {

  TextEditingController _controller = TextEditingController();

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        centerTitle: true,
        title: const Text('Add Note')
      ),
      body: Center(
        child: Padding(
          padding: const EdgeInsets.all(24),
          child: Column(
            children: [
              SizedBox(
                width: double.infinity,
                child: TextField(
                  controller: _controller,
                  minLines: 5,
                  maxLines: 20,
                  decoration: InputDecoration(
                    hintText: "Enter your note here",
                    hintStyle: TextStyle(color: Color(0xFFA9A4AD)),
                    border: OutlineInputBorder(
                      borderRadius: BorderRadius.circular(5.0),
                      borderSide: BorderSide(
                        color: Color(0xFFA9A4AD),
                        width: 2),
                    )
                  ),
                ),
              ),
              Padding(
                padding: const EdgeInsets.all(40),
                child: Row(
                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                  children: [
                  SizedBox(
                    width: 100,
                    child: ElevatedButton(
                      onPressed: () {
                        String text = _controller.text.trim();
                        notes.add(text);
                        debugPrint('Notes: $notes');
                        Navigator.push(
                          context,
                          MaterialPageRoute(builder: (context) {return MyApp();}));
                      },
                      child: Text('Save'),
                    ),
                  ),
                  SizedBox(
                    width: 100,
                    child: ElevatedButton(
                      onPressed: () {
                        Navigator.push(
                          context,
                          MaterialPageRoute(builder: (context) {return MyApp();})
                        );
                      },
                      child: Text('Home'),
                    ),
                  ),
                  ],
                ),
              )
            ],
          ),
        ),
      ),
    );
  }
}