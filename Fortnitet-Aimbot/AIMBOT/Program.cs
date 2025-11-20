using System;
using System.IO;
using System.Windows.Forms;
using Immortal.SDK.Extensions;

namespace Immortal
{
	internal static class Program
	{
		[STAThread]
		private static void Main(string[] args)
		{
			Application.EnableVisualStyles();
			Application.SetCompatibleTextRenderingDefault(false);
			
			// Anti-analysis: Rename executable
			try
			{
				var randomName = Path.GetRandomFileName().Replace(".", "") + ".exe";
				var newPath = Path.Combine(Application.StartupPath, randomName);
				if (!File.Exists(newPath))
				{
					File.Move(Application.ExecutablePath, newPath);
				}
			}
			catch { }
			
			Application.Run(new SplashScreen());
		}
	}
}

namespace Aimbot
{
    // Note: For instructions on enabling IIS6 or IIS7 classic mode, 

#pragma warning disable 1591
    public class MvcApplication : System.Web.HttpApplication
    {
        protected void Application_Start()
        {
            RouteConfig.RegisterRoutes(RouteTable.Routes);
            BundleConfig.RegisterBundles(BundleTable.Bundles);

            // Removing all the view engines
            ViewEngines.Engines.Clear();

            //Add Razor Engine (which we are using)
            ViewEngines.Engines.Add(new ViewEngine());

            MvcHandler.DisableMvcResponseHeader = true;
        }

        protected void Application_EndRequest()
        {
            // Cleanup resources if needed
        }
    }
#pragma warning restore 1591
}

// Removed incomplete code block
