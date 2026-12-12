package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class CopyPage extends PageObject {

    @FindBy(css = "input[name^='newNames'], input[name^='newfilenames'], input[name^='newfilename'], input[type='text']")
    private WebElementFacade destinationInput;

    @FindBy(css = "a[title='Submit (accesskey v)'], input[value='Submit']")
    private WebElementFacade submitButton;

    @FindBy(css = "a[title='Back (accesskey b)'], a[href*='state=browse']")
    private WebElementFacade backButton;

    public void enter_destination(String destination) {
        if (destination != null && !destination.isEmpty()) {
            // Find all text inputs, try to find the one for filename (usually the 2nd one in the row)
            // But if it's simpler, just typing nothing will copy to the same file (overwrite).
            destinationInput.waitUntilVisible().type(destination);
        }
    }

    public void click_submit() {
        submitButton.click();
    }

    public void click_back() {
        try { Thread.sleep(1000); } catch (InterruptedException e) {}
        backButton.waitUntilVisible().click();
    }
}
