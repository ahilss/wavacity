(function () {
  var APP_NAME = 'Wavacity';
  var APP_VERSION = 'APP_VERSION_STRING';
  var MAX_CRASH_REPORTS = 2;

  var crashReportCount = 0;

  var getBrowser = function () {
    var ua = navigator.userAgent;

    var match =
      /(Opera)(?:.*version|)[ \/]([\w.]+)/.exec(ua) ||
      /(OPR)[ \/]([\w.]+)/.exec(ua) ||
      /(Edg)[ \/]([\w.]+)/.exec(ua) ||
      /(MSIE) ([\w.]+)/.exec(ua) ||
      /(Chrome)[ \/]([\w.]+)/.exec(ua) ||
      /Version[ \/]([\w.]+) (Safari)/.exec(ua) ||
      /(Safari)[ \/]([\w.]+)/.exec(ua) ||
      /(Firefox)[ \/]([\w.]+)/.exec(ua) ||
      ua.indexOf('compatible') < 0 &&
      /(Mozilla)(?:.*? rv:([\w.]+)|)/.exec(ua) ||
      [];

    if (match[2] === 'Safari') {
      return {
        browser: match[2],
        version: match[1]
      };
    } else {
      return {
        browser: match[1] || '',
        version: match[2] || '0'
      };
    }
  };

  var getPlatform = function () {
    var ua = navigator.userAgent;

    var match =
      /(Windows NT) ([\w.]+)/.exec(ua) ||
      /(Mac OS X) ([\w.]+)/.exec(ua) ||
      /(CrOS) \w+ ([\w.]+)/.exec(ua) ||
      /(iPhone); .* OS ([\d_]+)/.exec(ua) ||
      /(iPad); .* OS ([\d_]+)/.exec(ua);

    var name = 'unknown';
    var version = '';

    if (match) {
      name = match[1];
      version = match[2];
    } else {
      var PLATFORMS = ['Android', 'iPhone', 'iPad', 'Windows', 'Macintosh', 'Linux', 'CrOS', 'NetBSD', 'OpenBSD', 'FreeBSD'];

      for (var i = 0; i < PLATFORMS.length; i++) {
        if (ua.indexOf(PLATFORMS[i]) !== -1) {
          name = PLATFORMS[i];
        }
      }
    }

    return {
      name: name,
      version: version
    };
  };

  var getBrowserPlatformString = function () {
    var browser = getBrowser();
    var platform = getPlatform();

    return browser.browser + ' ' + browser.version + ' (' +
        platform.name + ' ' + platform.version + ')';
  };

  var formatTimeUTC = function (date) {
    var formatTimeField = function (number) {
      return (number < 10 ? '0' : '') + number;
    };

    var yearString = formatTimeField(date.getUTCFullYear());
    var monthString = formatTimeField(date.getUTCMonth() + 1);
    var dayString = formatTimeField(date.getUTCDate());

    var dateString = yearString + monthString + dayString;

    var hourString = formatTimeField(date.getUTCHours());
    var minuteString = formatTimeField(date.getUTCMinutes());
    var secondString = formatTimeField(date.getUTCSeconds());

    var timeString = hourString + minuteString + secondString;

    return dateString + '_' + timeString;
  };

  var sendCrashReport = function (stack) {
    var browser = getBrowser();
    var browserVersion = parseInt(browser.version, 10);
    if (crashReportCount >= MAX_CRASH_REPORTS ||
        (browser.browser === 'Chrome' && browserVersion < 80)) {
      return;
    }
    crashReportCount++;

    var CRASH_REPORT_URL = 'https://crash.transitions.dj/';
    var minidumpId = 'crash_' + formatTimeUTC(new Date());

    var formData = new FormData();

    formData.append('prod', APP_NAME);
    formData.append('ver', APP_VERSION);
    formData.append('plat', getBrowserPlatformString());
    formData.append('guid', '');
    formData.append('minidump_id', minidumpId);

    formData.append('stack', stack);

    var request = new XMLHttpRequest();
    request.open('POST', CRASH_REPORT_URL);
    request.send(formData);
  };

  var reportError = function (message, error) {
    console.log('Exception thrown: ' + message);

    if (message === 'Script error.' && (!error || !error.stack)) {
      return;
    }

    var trace = error && error.stack ? message + '\n' + error.stack : message;
    sendCrashReport(trace);

    if (window.amplitude) {
      window.amplitude.getInstance().logEvent('error');
    }
  };

  window.addEventListener('error', function (event) {
    if (typeof event.message === 'string') {
      reportError(event.message, event.error);
    }
  });

  window.addEventListener('unhandledrejection', function (event) {
    var reason = event.reason;
    var message = reason && reason.message;

    if (typeof message !== 'string') {
      message = typeof reason === 'string' ?
        reason : 'Unhandled promise rejection';
    }

    reportError(message, reason);
  });
})();
