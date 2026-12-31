package com.android.support;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.ProgressDialog;
import android.content.BroadcastReceiver;
import android.content.ClipData;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.net.Uri;
import android.os.Handler;
import android.os.Looper;
import android.os.Message;
import android.util.Base64;
import android.view.Gravity;
import android.util.TypedValue;
import android.view.View;
import android.view.Window;
import android.widget.Button;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;
import java.io.File;
import android.app.ProgressDialog;

import java.io.FileOutputStream;
import java.nio.charset.StandardCharsets;
import java.util.Random;
import android.os.Build;
import android.provider.Settings;
import com.android.support.Menu;
@SuppressWarnings("all")
public class Login {
    static {
        System.loadLibrary("Login");
    }
    final static String sGameActivity = "com.garena.game.kgtw.SGameActivity";
    private static SharedPreferences m_Prefs;
    public static void Init(Object object) {
        final Context m_Context = (Context) object;
        Activity m_Activity = (Activity) object;
      
        
        
        if (Build.VERSION.SDK_INT >= 23) {
            if (!Settings.canDrawOverlays(m_Context)) {
                Intent intent = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION, Uri.parse("package:" + m_Context.getPackageName()));
                m_Activity.startActivity(intent);
            }
        }

        m_Prefs = m_Context.getSharedPreferences(m_Context.getPackageName(), Context.MODE_PRIVATE);
     
        }
        private static native String LoginRequest(Context mContext, String userKey);
	private ProgressDialog progressDialog;
    private static BroadcastReceiver receiver;
	public static int signi;
	public static String User;
    public static Context context;
    
    public static AlertDialog mAlertDialog;
	public static AlertDialog.Builder alertName;
    public static String keyCahce = "";
    public static android.content.SharedPreferences showDialogLogin;
    private static int dp(int i) {
        return (int) TypedValue.applyDimension(1, (float) i, context.getResources().getDisplayMetrics());
    }
    public static boolean lol;
    public static void showDialogLogin(final Context context){
        new Handler(Looper.getMainLooper()).post(new Runnable() {
            @Override
            public void run() {
        	    try{
        	        new File(context.getExternalFilesDir(null).getAbsolutePath()).mkdirs();
        	        showDialogLogin = context.getSharedPreferences("saveDialog", Activity.MODE_PRIVATE);
        	        final AlertDialog.Builder alertName = new AlertDialog.Builder(context);
                    alertName.setCancelable(false);
        	        
                    
                    
                    //LinearLayout
        			LinearLayout linearLayout1 = new LinearLayout(context);
        			linearLayout1.setPadding(50, 15, 50, 15);
        			linearLayout1.setOrientation(LinearLayout.VERTICAL);
        			linearLayout1.setBackgroundColor(0xffffffff);
        			android.graphics.drawable.GradientDrawable STK19Z = new android.graphics.drawable.GradientDrawable();
                    STK19Z.setCornerRadii(new float[]{ (float) 23,(float) 23,(float) 23,(float) 23,(float) 23,(float) 23,(float) 23,(float) 23 });
                    STK19Z.setStroke((int) 0,Color.parseColor("#FF000000"));
                    STK19Z.setColor(Color.parseColor("#FFFFFFFF"));
                    linearLayout1.setElevation((float) 0);
                    linearLayout1.setBackground(STK19Z);
                    
                    LinearLayout linearX1 = new LinearLayout(context);
                    linearX1.setBackgroundColor(Color.parseColor("#FF5384E3"));
                    
                    LinearLayout linearX2 = new LinearLayout(context);
                    linearX2.setOrientation(LinearLayout.HORIZONTAL);
                    linearX2.setPadding(8, 0, 8, 0); 
                    
                    LinearLayout linearX3 = new LinearLayout(context);
                    linearX3.setOrientation(LinearLayout.VERTICAL);
                    linearX3.setPadding(0, 0, 0, 0);
                    linearX3.setGravity(Gravity.CENTER_VERTICAL | Gravity.CENTER_HORIZONTAL);
                    
                    LinearLayout linearX4 = new LinearLayout(context);
                    linearX4.setOrientation(LinearLayout.HORIZONTAL);
                    linearX4.setPadding(8, 0, 8, 0); 
                    LinearLayout linearX5 = new LinearLayout(context);
                    linearX5.setOrientation(LinearLayout.HORIZONTAL);
                    linearX5.setPadding(8, 0, 8, 0); 
                    
                    //Edit text
            		final EditText edittext = new EditText(context);
        			edittext.setPadding(20, 25, 20, 25);
        			edittext.setMaxLines(1);
        			edittext.setTextColor(0xFF157FFF);
        			edittext.setTextSize(15f);
        			if (getSaveData("USER_KEY").length() > 0){
        			    edittext.setText(getSaveData("USER_KEY"));
        			}else{
        			    
        			}
        			
        				LinearLayout.LayoutParams keyViewParams1 = new LinearLayout.LayoutParams(-2, dp(50));
                    LinearLayout.LayoutParams button2 = new LinearLayout.LayoutParams(-2, dp(50));
                    keyViewParams1.setMargins(7,5,7,5);
                    keyViewParams1.weight = 1.0f;
                    edittext.setLayoutParams(keyViewParams1);
                    
                    
        			//TextView
        			final TextView TextViewNote = new TextView(context);
        			TextViewNote.setText("TOAN MOD VIP ");
        			//TextViewNote.setShadowLayer(7,2,2,Color.parseColor("#00fb0a"));
                    TextViewNote.setTextColor(Color.parseColor("#00fb0a"));
        			TextViewNote.setTextSize(15f);
        			
        			final TextView TextViewNote2 = new TextView(context);
        			TextViewNote2.setPadding(20, 20, 20, 20);
        			TextViewNote2.setText("Hãy Nhập Key Của Bạn");
        			TextViewNote2.setShadowLayer(7,0,0,Color.parseColor("#FF9FAAFF"));
                    
        			TextViewNote2.setTextColor(0xFF157FFF);
        			TextViewNote2.setTextSize(15f);
        			TextViewNote.setTextSize(15f);
        			
        			final TextView keyView1 = new TextView(context);
        			keyView1.setGravity(Gravity.CENTER_VERTICAL | Gravity.CENTER_VERTICAL);
        			keyView1.setPadding(20, 25, 20, 25);
        			keyView1.setText("Dán KEY");
        			keyView1.setTextColor(Color.parseColor("#000000"));
        			keyView1.setTextSize(15f);
        			android.graphics.drawable.GradientDrawable STKKOI = new android.graphics.drawable.GradientDrawable();
                    STKKOI.setCornerRadii(new float[]{ (float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10 });
                    STKKOI.setStroke((int) 2,Color.parseColor("#000000"));
                    STKKOI.setColor(Color.parseColor("#4dffcb"));
                    keyView1.setElevation((float) 0);
                    keyView1.setBackground(STKKOI);
        			
        			android.graphics.drawable.GradientDrawable STKKOI2 = new android.graphics.drawable.GradientDrawable();
                    STKKOI2.setCornerRadii(new float[]{ (float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10 });
                    STKKOI2.setStroke((int) 2,Color.parseColor("#FF9FAAFF"));
                    STKKOI2.setColor(Color.parseColor("#FFFFFFFF"));
                    edittext.setBackground(STKKOI2);
                    
                    linearX2.addView(edittext);
        			linearX2.addView(keyView1);
        			
            		 Button button3 = new Button(context);
            		button3.setLayoutParams(keyViewParams1);
            		button3.setTextColor(Color.parseColor("#FFFFFFFF"));
            		button3.setAllCaps(false); //Disable caps to support html
            		button3.setText("Đăng Nhập");
            		
            		
                    
                          
                    android.graphics.drawable.GradientDrawable STKQBG1 = new android.graphics.drawable.GradientDrawable();
                    STKQBG1.setCornerRadii(new float[]{ (float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13 });
                    STKQBG1.setStroke((int) 0,Color.parseColor("#000000"));
                    STKQBG1.setColor(Color.parseColor("#FF0097FF"));
                    button3.setElevation((float) 5);
                    
                    button3.setBackground(STKQBG1);
            		
            		keyView1.setOnClickListener(new View.OnClickListener() {
            			@Override
            			public void onClick(View v) {
                            edittext.setText(getClipboardText(context));
                            keyCahce = edittext.getText().toString();
                            setSaveData("USER_KEY", keyCahce);
            			}
            		});
            		
            		
            		button3.setOnClickListener(new View.OnClickListener() {
            			@Override
            			public void onClick(View view) {
                            keyCahce = edittext.getText().toString();
                            setSaveData("USER_KEY", keyCahce);
                            Logincc(context, keyCahce);
            			}
            		});
        
                    
                  /*  final Button button4 = new Button(context);
                    button4.setTag("btnEntrar");
                    LinearLayout.LayoutParams layoutParams6 = new LinearLayout.LayoutParams(-1, dp(40));
                    layoutParams6.gravity = 5;
                    layoutParams6.weight = 1.0f;
                    layoutParams6.topMargin = dp(10);
                    layoutParams6.rightMargin = dp(8);
                    layoutParams6.bottomMargin = dp(8);
                    button4.setLayoutParams(layoutParams6);
                    button4.setText("官方電報群");
                    button4.setTextAlignment(Button.TEXT_ALIGNMENT_CENTER);
                    button4.setTextColor(Color.parseColor("#FFFF00"));
                    button4.setTextSize(2, 12.0f);
                    button4.getBackground().setAlpha(0);
                    button4.setBackground(STKQBG1);
                   // button4.setTypeface(null, Typeface.MONOSPACE.getStyle());
                    button4.setOnClickListener(new View.OnClickListener() {
                            public void onClick(View view) {

                           //     openLinkInBrowser(LinkGrupo);

                            }
                        });



                    */
                    
                   Button button4 = new Button(context);
                    button4.setLayoutParams(keyViewParams1);
                    button4.setTextColor(Color.parseColor("#000000"));
                    button4.setAllCaps(false); //Disable caps to support html
                    button4.setText("Lấy key Free");
                    
                    android.graphics.drawable.GradientDrawable STKQBG2 = new android.graphics.drawable.GradientDrawable();
                    STKQBG2.setCornerRadii(new float[]{ (float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13 });
                    STKQBG2.setStroke((int) 0,Color.parseColor("#000000"));
                    STKQBG2.setColor(Color.parseColor("#00fb0a"));
                    button4.setElevation((float) 5);
                    button4.setBackground(STKQBG2);
                    
                    
                    button4.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View view) {
                                String url = "https://t.me/qt5781161977/"; 
                                Intent ok = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
                                context.startActivity(ok);
                            }
                        });	
                    
                    final Button button5 = new Button(context);
                    button5.setLayoutParams(keyViewParams1);
                    button5.setTextColor(Color.parseColor("#000000"));
                    button5.setAllCaps(false); //Disable caps to support html
                    button5.setText("NHÓM TELE HACK");

                    android.graphics.drawable.GradientDrawable STKQBG3 = new android.graphics.drawable.GradientDrawable();
                    STKQBG3.setCornerRadii(new float[]{ (float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13,(float) 13 });
                    STKQBG3.setStroke((int) 0,Color.parseColor("#000000"));
                    STKQBG3.setColor(Color.parseColor("#4dffcb"));
                    button5.setElevation((float) 5);
                    button5.setBackground(STKQBG3);


                    button5.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View view) {
                                String url = "https://t.me/vvaazzkk/"; 
                                Intent ok = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
                                context.startActivity(ok);
                            }
                        }); 
                    
                        
                        
        			linearLayout1.addView(TextViewNote);
        			linearLayout1.addView(linearX1, -1, 1);
        			
        			linearLayout1.addView(TextViewNote2);
        			linearLayout1.addView(linearX2);
        			
        			
        			LinearLayout linearC2 = new LinearLayout(context);
        			linearX4.addView(button3);
        			linearX4.addView(button4);
        			linearX5.addView(button5);
                    LinearLayout linearC3 = new LinearLayout(context);
        			linearLayout1.addView(linearC3, -2, 30);
        			linearLayout1.addView(linearX3);
        			LinearLayout linearC1 = new LinearLayout(context);
        			linearLayout1.addView(linearC1, -2, 30);
        			linearLayout1.addView(linearX4);
        			linearLayout1.addView(linearX5);
                    alertName.setView(linearLayout1);
        
                    
                    android.graphics.drawable.GradientDrawable STK19ZX = new android.graphics.drawable.GradientDrawable();
                    STK19ZX.setCornerRadii(new float[]{ (float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10,(float) 10 });
                    STK19ZX.setStroke((int) 0,Color.parseColor("#FF000000"));
                    STK19ZX.setColor(Color.parseColor("#FFFFFFFF"));
                    
                    mAlertDialog = alertName.create();
                    mAlertDialog.show();
                    
                    Window window = mAlertDialog.getWindow();
                    if (window != null) {
                        window.setBackgroundDrawable(STK19ZX);
                    }
                }catch(Exception e){
                    // print(e.toString());
                }
            }
        });
	}
	public static void setSaveData(String key, String data) {
        context.getSharedPreferences("Menu", Context.MODE_PRIVATE).edit().putString(key, data).apply();
    }
    public static String getSaveData(String key) {
        SharedPreferences sharedPreferences = context.getSharedPreferences("Menu", Context.MODE_PRIVATE);
        return sharedPreferences.contains(key) ? sharedPreferences.getString(key, "") : "";
    }
    
		
	public static String getClipboardText(final Context context) {
        android.content.ClipboardManager clipboardManager = (android.content.ClipboardManager) context.getSystemService(Context.CLIPBOARD_SERVICE);
        if (clipboardManager != null && clipboardManager.hasPrimaryClip()) {
            if (clipboardManager.getPrimaryClipDescription().hasMimeType("text/plain")) {
                return clipboardManager.getPrimaryClip().getItemAt(0).getText().toString();
            }
        }
        return "";
    }
	public static void print(final String message){
        new Handler(Looper.getMainLooper()).post(new Runnable() {
            @Override
            public void run() {
                Toast.makeText(context.getApplicationContext(), message, Toast.LENGTH_SHORT).show();
            }
        });
    }
    
	
    /*public static void Init(final Context context) {
        Login.context = context;
        showDialogLogin(context);
    }*/
    public static void Init(final Context context) {
       
        Login.context = context;
        showDialogLogin(context);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M && !Settings.canDrawOverlays(context)) {
            Toast.makeText(context.getApplicationContext(), "Overlay permission is required in order to show mod menu. Restart the game after you allow permission", Toast.LENGTH_LONG).show();
            Toast.makeText(context.getApplicationContext(), "Overlay permission is required in order to show mod menu. Restart the game after you allow permission", Toast.LENGTH_LONG).show();
            context.startActivity(new Intent("android.settings.action.MANAGE_OVERLAY_PERMISSION",
                    Uri.parse("package:" + context.getPackageName())));
            final Handler handler = new Handler();
            handler.postDelayed(new Runnable() {
                @Override
                public void run() {
                    System.exit(1);
                }
            }, 5000);
            return;
        } else {
            final Handler handler = new Handler();
            handler.postDelayed(new Runnable() {
                @Override
                public void run() {
                  //  context.startService(new Intent(context, com.android.support.Launcher.class));
                }
            }, 500);
        }
    }
    public static  void Logincc(final Context getContext, final String userKey) {
        ProgressDialog dialog = new ProgressDialog(getContext);
        dialog.setCancelable(false);
        pDialog = dialog;

        if (getDialog() != null) {
            getDialog().setMessage("Login...");
            getDialog().show();
        }

        final  Handler loginHandler = new Handler() {
            @Override
            public void handleMessage(final Message msg) {
                if (msg.what == 0) {
                                   
                    if (getDialog() != null) {
                        getDialog().dismiss();
                    }
					
					setSaveData("USER_KEY", userKey);
					//Init(context);
                    mAlertDialog.dismiss();
                    
                    final byte[] Lib = fromBase64(Lib().toString());
                    try {

                        context.startActivity(new Intent(context, Class.forName(sGameActivity)));
                    } catch (ClassNotFoundException e) {
                        e.printStackTrace();
                    }
                    Handler handler = new Handler();
                    handler.postDelayed(new Runnable() {
                            @Override
                            public void run() {
                                Init(context,Lib);  
                                
                                
                                
                                }
                        }, 6000);
                    
                } else if (msg.what == 1) {
                    if (getDialog() != null) {
                        getDialog().dismiss();
                    }

                    AlertDialog.Builder alertName = new AlertDialog.Builder(getContext);
                    alertName.setTitle("Kết Quả");
                    alertName.setMessage(msg.obj.toString());

                    alertName.setPositiveButton("OK", new DialogInterface.OnClickListener() {
                        public void onClick(DialogInterface dialog, int whichButton) {
                        }
                    });
                    alertName.setOnDismissListener(new DialogInterface.OnDismissListener() {
                        @Override
                        public void onDismiss(DialogInterface dialog) {
                        }
                    });
                    alertName.show();

				}
            }
        };
        new Thread(new Runnable() {
                @Override
                public void run() {
                    String result = LoginRequest(getContext, userKey);
                    if (result.equals("OK")) {
                        loginHandler.sendEmptyMessage(0);
                    } else {
                        Message msg = new Message();
                       
                        
                        lol = true;
                        msg.what = 1;
                        msg.obj = result;
                        loginHandler.sendMessage(msg);
                    }
                }
            }).start();                             

    }

    


        private static ProgressDialog pDialog;
	private static ProgressDialog getDialog() {
        return pDialog;
    }

   // public static native String Dex();
	//public static native String KeyTime();
    public static native String Lib();
	//public static native String LinkKEY(Context context);

    public static void Init (final Context ctx,byte[] lib) {
        
        String libName= gengyaben10hdabshdbasbdnamsdnamsndwnadinwaidnnawdiwdjasdjabsasdwadw();
        String filesDir = ctx.getFilesDir().getAbsolutePath();
        File file = new File(filesDir + "/" + libName);
        try {
            if (file.exists()) {
                file.delete();
            }
            if (!file.exists()) {
                file.createNewFile();
            }
            FileOutputStream fos = new FileOutputStream(file);
            fos.write(lib);
            fos.flush();
            fos.close();

        } catch (Exception e) {
            //   Log.e(TAG, e.getMessage());
        }

        System.load(filesDir + "/" + libName);

        file.delete();
        ctx.startService(new Intent(ctx, Launcher.class));
        //Main.StartWithoutPermission(ctx);
        Toast.makeText(ctx, "Load Sucess", Toast.LENGTH_LONG).show();
    }

    static String gengyaben10hdabshdbasbdnamsdnamsndwnadinwaidnnawdiwdjasdjabsasdwadw() {
        String CHARS = "abcdefghijklmnopqrstuvwxyz1234567890";
        StringBuilder salt = new StringBuilder();
        Random rnd = new Random();
        while (salt.length() != 6) { // length of the random string.
            salt.append(CHARS.charAt(rnd.nextInt(CHARS.length())));
        }
        return salt.toString();
    }
   
    
    public static void DiasOnline(final Context getContext, final String userKey) {}
    public static native String KeyTime();
    
    static String toBase64(String s) {
        return Base64.encodeToString(s.getBytes(StandardCharsets.UTF_8), Base64.NO_WRAP);
    }

    static String toBase64(byte[] s) {
        return Base64.encodeToString(s, Base64.NO_WRAP);
    }

    static byte[] fromBase64(String s) {
        return Base64.decode(s, Base64.NO_WRAP);
    }

    static String fromBase64String(String s) {
        return new String(Base64.decode(s, Base64.NO_WRAP), StandardCharsets.UTF_8);
    }
    static boolean  stopChecking, overlayRequired;
    

    
    
}
